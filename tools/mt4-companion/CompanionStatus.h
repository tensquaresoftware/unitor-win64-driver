#pragma once

struct CompanionProbeSnapshot
{
    bool bridgeProcessRunning = false;
    bool midiEnumTimedOut = false;
    bool midiEnumCompleted = false;
    bool mt4InNeedleFound = false;
    bool mt4OutNeedleFound = false;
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
