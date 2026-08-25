#include "CompanionMidiEnum.h"

#include "CompanionHiddenChild.h"

#include <mmsystem.h>
#include <vector>

namespace
{
void appendOutNames(std::vector<std::wstring>& names)
{
    const UINT count = midiOutGetNumDevs();
    for (UINT index = 0; index < count; ++index)
    {
        MIDIOUTCAPSW caps = {};
        if (midiOutGetDevCapsW(index, &caps, sizeof(caps)) == MMSYSERR_NOERROR)
        {
            names.push_back(caps.szPname);
        }
    }
}

void appendInNames(std::vector<std::wstring>& names)
{
    const UINT count = midiInGetNumDevs();
    for (UINT index = 0; index < count; ++index)
    {
        MIDIINCAPSW caps = {};
        if (midiInGetDevCapsW(index, &caps, sizeof(caps)) == MMSYSERR_NOERROR)
        {
            names.push_back(caps.szPname);
        }
    }
}

void writeUtf8Line(HANDLE out, const std::wstring& name)
{
    const std::string utf8 = wideToUtf8(name) + "\n";
    DWORD written = 0;
    WriteFile(out, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
}
} // namespace

int runEnumMidiNamesCommand()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (out == nullptr || out == INVALID_HANDLE_VALUE)
    {
        return 1;
    }
    std::vector<std::wstring> names;
    appendOutNames(names);
    appendInNames(names);
    for (const std::wstring& name : names)
    {
        writeUtf8Line(out, name);
    }
    return 0;
}

void fillSnapshotFromBoundedMidiEnum(CompanionProbeSnapshot& snapshot)
{
    std::wstring self;
    std::string error;
    if (!resolveSelfExecutablePath(self, error))
    {
        applyMidiEnumOutcome(true, {}, snapshot);
        return;
    }
    CompanionHiddenChild child;
    child.exe = self;
    child.arguments = kCompanionEnumFlag;
    child.timeoutMs = kMidiEnumTimeoutMs;
    CompanionHiddenChildResult result;
    if (!runHiddenChild(child, result) || !result.spawned || result.timedOut
        || result.exitCode != 0)
    {
        applyMidiEnumOutcome(true, {}, snapshot);
        return;
    }
    applyMidiEnumOutcome(false, splitPortNameLines(result.stdoutText), snapshot);
}
