#include "CompanionPorts.h"

#include <sstream>

namespace
{
const char kMt4Prefix[] = "MT4 ";
const char kMt4HashPrefix[] = "MT4 #";

bool startsWith(const std::string& name, const char* prefix)
{
    const std::size_t length = std::char_traits<char>::length(prefix);
    return name.size() >= length && name.compare(0, length, prefix) == 0;
}

bool nameHasMt4FaceNeedle(const std::string& name, const char* face)
{
    const std::string unitOne = std::string(kMt4Prefix) + face + ' ';
    if (startsWith(name, unitOne.c_str()))
    {
        return true;
    }
    if (!startsWith(name, kMt4HashPrefix))
    {
        return false;
    }
    const std::string needle = std::string(" ") + face + ' ';
    return name.find(needle) != std::string::npos;
}
} // namespace

bool nameHasMt4InNeedle(const std::string& name)
{
    return nameHasMt4FaceNeedle(name, "In");
}

bool nameHasMt4OutNeedle(const std::string& name)
{
    return nameHasMt4FaceNeedle(name, "Out");
}

void applyPortNamesToSnapshot(
    const std::vector<std::string>& names,
    CompanionProbeSnapshot& snapshot)
{
    snapshot.mt4InNeedleFound = false;
    snapshot.mt4OutNeedleFound = false;
    snapshot.mt4PortNames.clear();
    snapshot.mt4InNames.clear();
    snapshot.mt4OutNames.clear();
    for (const std::string& name : names)
    {
        const bool hasIn = nameHasMt4InNeedle(name);
        const bool hasOut = nameHasMt4OutNeedle(name);
        if (hasIn)
        {
            snapshot.mt4InNeedleFound = true;
            snapshot.mt4InNames.push_back(name);
        }
        if (hasOut)
        {
            snapshot.mt4OutNeedleFound = true;
            snapshot.mt4OutNames.push_back(name);
        }
        if (hasIn || hasOut)
        {
            snapshot.mt4PortNames.push_back(name);
        }
    }
}

std::vector<std::string> splitPortNameLines(const std::string& text)
{
    std::vector<std::string> names;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (!line.empty())
        {
            names.push_back(line);
        }
    }
    return names;
}

void applyMidiEnumOutcome(
    bool timedOut,
    const std::vector<std::string>& names,
    CompanionProbeSnapshot& snapshot)
{
    snapshot.midiEnumTimedOut = timedOut;
    snapshot.midiEnumCompleted = !timedOut;
    snapshot.mt4InNeedleFound = false;
    snapshot.mt4OutNeedleFound = false;
    snapshot.mt4PortNames.clear();
    snapshot.mt4InNames.clear();
    snapshot.mt4OutNames.clear();
    if (timedOut)
    {
        return;
    }
    applyPortNamesToSnapshot(names, snapshot);
}

void applyMidiEnumFailed(CompanionProbeSnapshot& snapshot)
{
    snapshot.midiEnumTimedOut = false;
    snapshot.midiEnumCompleted = false;
    snapshot.mt4InNeedleFound = false;
    snapshot.mt4OutNeedleFound = false;
    snapshot.mt4PortNames.clear();
    snapshot.mt4InNames.clear();
    snapshot.mt4OutNames.clear();
}

void applyBoundedMidiEnumChildResult(
    const CompanionMidiEnumChildOutcome& child,
    CompanionProbeSnapshot& snapshot)
{
    if (!child.spawned)
    {
        applyMidiEnumFailed(snapshot);
        return;
    }
    if (child.timedOut)
    {
        applyMidiEnumOutcome(true, {}, snapshot);
        return;
    }
    if (child.exitCode != 0)
    {
        applyMidiEnumFailed(snapshot);
        return;
    }
    applyMidiEnumOutcome(false, splitPortNameLines(child.stdoutText), snapshot);
}

void applyMidiEnumRunResult(
    bool runOk,
    const CompanionMidiEnumChildOutcome& child,
    CompanionProbeSnapshot& snapshot)
{
    if (child.timedOut)
    {
        applyMidiEnumOutcome(true, {}, snapshot);
        return;
    }
    if (!runOk)
    {
        applyMidiEnumFailed(snapshot);
        return;
    }
    applyBoundedMidiEnumChildResult(child, snapshot);
}
