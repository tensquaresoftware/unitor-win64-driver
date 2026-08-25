#include "CompanionCopy.h"

#include <cstring>
#include <vector>

namespace
{
const char kSessionOkText[] = "Bridge session: OK";
const char kSessionFailedText[] = "Bridge session: Failed";
const char kSessionIncompleteText[] = "Bridge session: Incomplete";
const char kMidiOkText[] = "Windows MIDI Services: OK";
const char kMidiNotRespondingText[] = "Windows MIDI Services: Not responding";
const char kMidiUnknownText[] = "Windows MIDI Services: Unknown";
const char kPortsHeader[] = "MIDI ports present:";
const char kInputsPrefix[] = "\xE2\x96\xB8 Inputs: ";
const char kOutputsPrefix[] = "\xE2\x96\xB8 Outputs: ";
const char kNoneToken[] = "None";
const char kUnknownToken[] = "unknown";
const char kUsbConnectedText[] = "MT4 USB: connected";
const char kUsbUnknownText[] = "MT4 USB: unknown";
const char kUsbMissingPrefix[] = "MT4 USB: not seen. ";
const char kActivityPrefix[] = "Companion: ";
const char kNameJoin[] = " | ";

std::string joinPortNames(const std::vector<std::string>& names)
{
    if (names.empty())
    {
        return kNoneToken;
    }
    std::string text;
    for (std::size_t index = 0; index < names.size(); ++index)
    {
        if (index != 0)
        {
            text += kNameJoin;
        }
        text += names[index];
    }
    return text;
}

std::string formatPortFaceLine(const char* prefix, const std::string& names)
{
    return std::string(prefix) + names;
}

const char kNoteUsbMissing[] =
    "Unplug the MT4 USB cable, plug it back in, then use Restart Bridge Session "
    "and rescan MIDI in your DAW.";
const char kNoteUsbUnknown[] = "Check the MT4 USB cable, then try Restart Bridge Session.";
const char kNoteMidiStuck[] =
    "Close your DAW, then use Repair Windows MIDI Service. Windows may ask for permission.";
const char kNoteSessionFailed[] =
    "Use Restart Bridge Session to start one Windows MIDI Services session.";
const char kNotePortsMissing[] = "Use Restart Bridge Session, then rescan MIDI in your DAW.";
const char kNoteStopFailed[] =
    "Close the Bridge window if it is still open, then try Restart Bridge Session again.";
const char kNoteStartFailed[] =
    "Try Restart Bridge Session again. If it still fails, unplug and replug the MT4.";
const char kNoteRepairCancelled[] =
    "Repair did not run. You can try Repair Windows MIDI Service again.";
const char kNoteRepairFailed[] =
    "Try Repair Windows MIDI Service again. A Windows reboot is last resort.";
const char kNoteUpdateFailed[] =
    "Use Exit on the notification-area icon, then open Unitor MT4 Companion again.";
const char kNoteLogonFailed[] = "Start with Windows was not saved. Try the checkbox again.";

std::string withNotePrefix(const char* body)
{
    return std::string(kCompanionNotePrefix) + body;
}

bool activityIs(const char* detail, const char* expected)
{
    return detail != nullptr && std::strcmp(detail, expected) == 0;
}

bool activityIsBusy(const char* detail)
{
    return activityIs(detail, kCompanionActivityChecking)
        || activityIs(detail, kCompanionActivityRestarting)
        || activityIs(detail, kCompanionActivityRepairing)
        || activityIs(detail, kRestartSuccessMessage)
        || activityIs(detail, kRepairSuccessMessage);
}

std::string formatHealthNote(const CompanionStatusFacts& facts, const CompanionUsbFact& usb)
{
    if (facts.windowsMidiStuck)
    {
        return withNotePrefix(kNoteMidiStuck);
    }
    if (usb.probed && !usb.present)
    {
        return withNotePrefix(kNoteUsbMissing);
    }
    if (facts.sessionFailed)
    {
        return withNotePrefix(kNoteSessionFailed);
    }
    if (!usb.present && !usb.probed)
    {
        return withNotePrefix(kNoteUsbUnknown);
    }
    if (!facts.portsPresent)
    {
        return withNotePrefix(kNotePortsMissing);
    }
    return withNotePrefix(kCompanionNoteHealthy);
}

std::string formatErrorNote(const char* detail)
{
    if (activityIs(detail, kRestartStopFailedMessage))
    {
        return withNotePrefix(kNoteStopFailed);
    }
    if (activityIs(detail, kRestartStartFailedMessage))
    {
        return withNotePrefix(kNoteStartFailed);
    }
    if (activityIs(detail, kRepairCancelledMessage))
    {
        return withNotePrefix(kNoteRepairCancelled);
    }
    if (activityIs(detail, kRepairFailedMessage))
    {
        return withNotePrefix(kNoteRepairFailed);
    }
    if (activityIs(detail, kCompanionActivityUpdateFailed))
    {
        return withNotePrefix(kNoteUpdateFailed);
    }
    if (activityIs(detail, kCompanionActivityLogonFailed))
    {
        return withNotePrefix(kNoteLogonFailed);
    }
    return {};
}
} // namespace

CompanionSessionDisplay companionSessionDisplay(const CompanionStatusFacts& facts)
{
    if (facts.sessionFailed)
    {
        return CompanionSessionDisplay::Failed;
    }
    if (facts.sessionOk)
    {
        return CompanionSessionDisplay::Ok;
    }
    return CompanionSessionDisplay::Incomplete;
}

std::string formatBridgeSessionLabel(const CompanionStatusFacts& facts)
{
    switch (companionSessionDisplay(facts))
    {
    case CompanionSessionDisplay::Ok:
        return kSessionOkText;
    case CompanionSessionDisplay::Failed:
        return kSessionFailedText;
    case CompanionSessionDisplay::Incomplete:
        return kSessionIncompleteText;
    default:
        return kSessionIncompleteText;
    }
}

std::string formatWindowsMidiServicesLabel(
    const CompanionStatusFacts& facts,
    const CompanionProbeSnapshot& snapshot)
{
    if (facts.windowsMidiStuck)
    {
        return kMidiNotRespondingText;
    }
    if (!snapshot.midiEnumCompleted)
    {
        return kMidiUnknownText;
    }
    return kMidiOkText;
}

std::string formatMidiPortsLabel(const CompanionProbeSnapshot& snapshot)
{
    std::string inputs = kUnknownToken;
    std::string outputs = kUnknownToken;
    if (snapshot.midiEnumCompleted && !snapshot.midiEnumTimedOut)
    {
        inputs = joinPortNames(snapshot.mt4InNames);
        outputs = joinPortNames(snapshot.mt4OutNames);
    }
    return std::string(kPortsHeader) + "\r\n" + formatPortFaceLine(kInputsPrefix, inputs) + "\r\n"
        + formatPortFaceLine(kOutputsPrefix, outputs);
}

std::string formatUsbCableLabel(const CompanionUsbFact& usb)
{
    if (usb.present)
    {
        return kUsbConnectedText;
    }
    if (!usb.probed)
    {
        return kUsbUnknownText;
    }
    return std::string(kUsbMissingPrefix) + kUsbReminderText;
}

std::string formatCompanionFactsBlock(
    const CompanionStatusFacts& facts,
    const CompanionProbeSnapshot& probe,
    const CompanionUsbFact& usb)
{
    return formatWindowsMidiServicesLabel(facts, probe) + "\r\n" + formatBridgeSessionLabel(facts) + "\r\n"
        + formatUsbCableLabel(usb) + "\r\n" + formatMidiPortsLabel(probe);
}

std::string formatCompanionActivity(const char* detail)
{
    if (detail == nullptr)
    {
        return kActivityPrefix;
    }
    return std::string(kActivityPrefix) + detail;
}

std::string formatCompanionNote(
    const CompanionStatusFacts& facts,
    const CompanionUsbFact& usb,
    const char* activityDetail)
{
    if (activityIsBusy(activityDetail))
    {
        return withNotePrefix(kCompanionNoteWait);
    }
    const std::string errorNote = formatErrorNote(activityDetail);
    if (!errorNote.empty())
    {
        return errorNote;
    }
    return formatHealthNote(facts, usb);
}

const char* companionActivityAfterSnapshot(bool logonSyncFailed, const char* preservedUtf8)
{
    if (preservedUtf8 != nullptr && preservedUtf8[0] != '\0')
    {
        return preservedUtf8;
    }
    if (logonSyncFailed)
    {
        return kCompanionActivityLogonFailed;
    }
    return kCompanionActivityReady;
}
