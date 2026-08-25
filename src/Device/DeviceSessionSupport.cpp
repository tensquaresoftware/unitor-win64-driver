#include "Device/DeviceSession.h"

#include <cstdio>
#include <iostream>
#include <sstream>
#include <vector>

std::string formatPortCableFailure(
    const char* direction,
    std::size_t portIndex,
    uint8_t cableIndex,
    const std::string& detail)
{
    std::ostringstream stream;
    stream << direction << " failed on Port " << (portIndex + 1)
           << " (cable index " << static_cast<unsigned>(cableIndex) << "): " << detail;
    return stream.str();
}

void DeviceSession::recordPumpFailure(const std::string& message)
{
    bool firstFailure = false;
    {
        std::lock_guard<std::mutex> lock(pumpErrorMutex_);
        if (pumpError_.empty())
        {
            pumpError_ = message;
            firstFailure = true;
        }
    }
    stopPump_.store(true);
    if (firstFailure)
    {
        std::cerr << "MIDI I/O pump failed: " << message << '\n' << std::flush;
    }
}

bool isUniversalDeviceInquiry(const uint8_t* midiBytes, std::size_t byteCount) noexcept
{
    // F0 7E <channel> 06 01 F7
    if (midiBytes == nullptr || byteCount < 6)
    {
        return false;
    }
    return midiBytes[0] == 0xF0 && midiBytes[1] == 0x7E && midiBytes[3] == 0x06
        && midiBytes[4] == 0x01 && midiBytes[byteCount - 1] == 0xF7;
}

bool isIdentityReply(const uint8_t* midiBytes, std::size_t byteCount) noexcept
{
    // F0 7E <channel> 06 02 ...
    if (midiBytes == nullptr || byteCount < 5)
    {
        return false;
    }
    return midiBytes[0] == 0xF0 && midiBytes[1] == 0x7E && midiBytes[3] == 0x06
        && midiBytes[4] == 0x02;
}

std::string formatMidiBytesHex(const uint8_t* midiBytes, std::size_t byteCount)
{
    if (midiBytes == nullptr || byteCount == 0)
    {
        return {};
    }

    // Lab dumps stay short; Identity Reply is 15 bytes — cap avoids log floods.
    constexpr std::size_t kMaxHexBytes = 64;
    const std::size_t shown = (byteCount < kMaxHexBytes) ? byteCount : kMaxHexBytes;

    std::string out;
    out.reserve(shown * 3 + 16);
    char token[4] = {};
    for (std::size_t index = 0; index < shown; ++index)
    {
        if (index > 0)
        {
            out.push_back(' ');
        }
        std::snprintf(
            token,
            sizeof(token),
            "%02X",
            static_cast<unsigned>(midiBytes[index]));
        out.append(token);
    }
    if (byteCount > kMaxHexBytes)
    {
        out.append(" ...");
    }
    return out;
}

namespace
{
void appendLongSysexGapProbeFields(
    std::ostream& out,
    const LongSysexGapProbeSnapshot& gap,
    std::size_t framedByteCount)
{
    // Steady path: min armed only. Extra fields when the probe saw trouble.
    out << " gap_min_armed=" << gap.minArmedUrbs;
    if (gap.minArmedUrbs == 0)
    {
        out << " gap_armed_starved=yes";
    }
    if (gap.rejectEnqueue != 0)
    {
        out << " gap_reject_enq=" << gap.rejectEnqueue;
    }
    if (gap.enqueuedSize0 != 0)
    {
        out << " gap_enq0=" << gap.enqueuedSize0;
    }
    if (gap.sysexF5Strips != 0 || gap.stickyF5SysexPreserves != 0)
    {
        out << " gap_f5_sysex=" << gap.sysexF5Strips
            << " gap_f5_preserve=" << gap.stickyF5SysexPreserves;
    }
    if (gap.holdPushMidiBytes != 0 && gap.holdPushMidiBytes != framedByteCount)
    {
        out << " gap_hold_push=" << gap.holdPushMidiBytes << " gap_push_vs_send=mismatch";
    }
}
} // namespace

void logLongSysexSendToHost(const LongSysexSendToHostLog& log)
{
    if (log.byteCount < 512 || log.midiBytes == nullptr || log.midiBytes[0] != 0xF0
        || log.midiBytes[log.byteCount - 1] != 0xF7)
    {
        return;
    }
    const std::size_t edge = (log.byteCount < 4) ? log.byteCount : 4;
    std::cerr << "device→host: long SysEx SendToHost ok (in_port=" << (log.inPortIndex + 1)
              << " bytes=" << log.byteCount
              << " head=" << formatMidiBytesHex(log.midiBytes, edge)
              << " tail="
              << formatMidiBytesHex(log.midiBytes + log.byteCount - edge, edge)
              << " deliver_hw=" << log.deliverHighWater;
    if (log.gapProbe != nullptr)
    {
        appendLongSysexGapProbeFields(std::cerr, *log.gapProbe, log.byteCount);
    }
    std::cerr << ")\n" << std::flush;
}

void logDeviceInquiryHostOut(const DeviceInquiryHostOutDiag& diag)
{
    std::cerr << "host→device: Device Inquiry WriteBulk ok (out_port="
              << (diag.outPortIndex + 1) << " midi_bytes=" << diag.midiBytes
              << " encoded_bytes=" << diag.encodedBytes
              << " f5_switch=" << (diag.includedF5 ? "yes" : "no")
              << " ring_active=" << (diag.ringActive ? "yes" : "no")
              << " ms_since_ring_arm=" << diag.msSinceRing
              << " pending_urbs=" << diag.pendingUrbs << "/" << diag.urbSlotCount
              << " first_after_start=" << (diag.firstAfterStart ? "yes" : "no") << ")\n"
              << std::flush;
}

MidiPushView maybePrependLostLeadingF0(
    bool armRepair,
    const uint8_t* midiBytes,
    std::size_t byteCount,
    std::vector<uint8_t>& repairStorage)
{
    // Lost leading F0: Matrix body starts 10 06…. Emagic demux often delivers
    // that as a lone 0x10 span (then 0x06…), not as a same-span 10 06 pair.
    if (!armRepair || midiBytes == nullptr || byteCount < 1 || midiBytes[0] != 0x10)
    {
        return {midiBytes, byteCount};
    }
    if (byteCount >= 2 && midiBytes[1] != 0x06)
    {
        return {midiBytes, byteCount};
    }
    repairStorage.clear();
    repairStorage.push_back(0xF0);
    repairStorage.insert(repairStorage.end(), midiBytes, midiBytes + byteCount);
    const std::size_t headBytes = (byteCount < 2) ? byteCount : 2;
    std::cerr << "SysEx leading-F0 repair: prepended F0 (span_len=" << byteCount
              << " head_was=" << formatMidiBytesHex(midiBytes, headBytes) << ")\n"
              << std::flush;
    return {repairStorage.data(), repairStorage.size()};
}

void logFirstBurstSpan(const FirstBurstDiag& diag)
{
    if (diag.midiBytes == nullptr || diag.byteCount == 0)
    {
        return;
    }
    std::cerr << "first-burst IN: cable=" << static_cast<unsigned>(diag.cableIndex)
              << " span_len=" << diag.byteCount
              << " head=" << formatMidiBytesHex(diag.midiBytes, diag.byteCount)
              << " has_f0=" << ((diag.midiBytes[0] == 0xF0) ? "yes" : "no")
              << " holding=" << (diag.holding ? "yes" : "no")
              << " held=" << diag.heldSize << " pending_urbs=" << diag.pendingUrbs
              << "\n"
              << std::flush;
}

bool isMatrixDumpReply(const uint8_t* midiBytes, std::size_t byteCount) noexcept
{
    if (midiBytes == nullptr || byteCount < 5 || midiBytes[0] != 0xF0)
    {
        return false;
    }
    return midiBytes[1] == 0x10 && midiBytes[2] == 0x06
        && (midiBytes[3] == 0x01 || midiBytes[3] == 0x03);
}

bool isExactMatrixDumpLength(std::size_t byteCount) noexcept
{
    return byteCount == 275 || byteCount == 351;
}

bool isMatrixDumpRequest(const uint8_t* midiBytes, std::size_t byteCount) noexcept
{
    return midiBytes != nullptr && byteCount == 7 && midiBytes[0] == 0xF0
        && midiBytes[1] == 0x10 && midiBytes[2] == 0x06 && midiBytes[3] == 0x04
        && midiBytes[6] == 0xF7;
}
