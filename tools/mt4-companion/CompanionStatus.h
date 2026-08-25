#pragma once

#include <string>
#include <vector>

struct CompanionProbeSnapshot
{
    bool bridgeProcessRunning = false;
    bool midiEnumTimedOut = false;
    bool midiEnumCompleted = false;
    bool mt4InNeedleFound = false;
    bool mt4OutNeedleFound = false;
    std::vector<std::string> mt4PortNames;
    std::vector<std::string> mt4InNames;
    std::vector<std::string> mt4OutNames;
};

struct CompanionStatusFacts
{
    bool sessionOk = false;
    bool sessionFailed = false;
    bool windowsMidiStuck = false;
    bool portsPresent = false;
};

CompanionStatusFacts classifyCompanionStatus(const CompanionProbeSnapshot& snapshot);

bool companionRestartEnabled(const CompanionStatusFacts& facts);
bool companionRepairEnabled(const CompanionStatusFacts& facts);
void companionActionEnablement(
    const CompanionStatusFacts& facts,
    bool busy,
    bool& restartEnabled,
    bool& repairEnabled);
