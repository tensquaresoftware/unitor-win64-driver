#include "CompanionMidiEnum.h"

#include "CompanionHiddenChild.h"
#include "CompanionRecovery.h"

#include <mmsystem.h>
#include <vector>

namespace
{
bool appendOutNames(std::vector<std::wstring>& names)
{
    const UINT count = midiOutGetNumDevs();
    for (UINT index = 0; index < count; ++index)
    {
        MIDIOUTCAPSW caps = {};
        if (midiOutGetDevCapsW(index, &caps, sizeof(caps)) != MMSYSERR_NOERROR)
        {
            return false;
        }
        names.push_back(caps.szPname);
    }
    return true;
}

bool appendInNames(std::vector<std::wstring>& names)
{
    const UINT count = midiInGetNumDevs();
    for (UINT index = 0; index < count; ++index)
    {
        MIDIINCAPSW caps = {};
        if (midiInGetDevCapsW(index, &caps, sizeof(caps)) != MMSYSERR_NOERROR)
        {
            return false;
        }
        names.push_back(caps.szPname);
    }
    return true;
}

bool writeUtf8Line(HANDLE out, const std::wstring& name)
{
    const std::string utf8 = wideToUtf8(name) + "\n";
    DWORD written = 0;
    return WriteFile(out, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr) != 0
        && written == utf8.size();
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
    if (!appendOutNames(names) || !appendInNames(names))
    {
        return 1;
    }
    for (const std::wstring& name : names)
    {
        if (!writeUtf8Line(out, name))
        {
            return 1;
        }
    }
    return 0;
}

void fillSnapshotFromBoundedMidiEnum(CompanionProbeSnapshot& snapshot)
{
    std::wstring self;
    std::string error;
    if (!resolveSelfExecutablePath(self, error))
    {
        applyMidiEnumFailed(snapshot);
        return;
    }
    CompanionHiddenChild child;
    child.exe = self;
    child.arguments = kCompanionEnumFlag;
    child.timeoutMs = static_cast<DWORD>(kMidiEnumTimeoutSeconds) * 1000;
    CompanionHiddenChildResult result;
    const bool ok = runHiddenChild(child, result);
    CompanionMidiEnumChildOutcome outcome;
    outcome.spawned = result.spawned;
    outcome.timedOut = result.timedOut;
    outcome.exitCode = result.exitCode;
    outcome.stdoutText = result.stdoutText;
    applyMidiEnumRunResult(ok, outcome, snapshot);
}
