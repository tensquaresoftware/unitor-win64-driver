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
    for (const std::string& name : names)
    {
        if (nameHasMt4InNeedle(name))
        {
            snapshot.mt4InNeedleFound = true;
        }
        if (nameHasMt4OutNeedle(name))
        {
            snapshot.mt4OutNeedleFound = true;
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
    if (timedOut)
    {
        return;
    }
    applyPortNamesToSnapshot(names, snapshot);
}
