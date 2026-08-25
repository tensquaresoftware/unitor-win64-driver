#include "CompanionStatus.h"

CompanionStatusFacts classifyCompanionStatus(const CompanionProbeSnapshot& snapshot)
{
    CompanionStatusFacts facts;
    facts.sessionFailed = !snapshot.bridgeProcessRunning;
    facts.windowsMidiStuck = snapshot.midiEnumTimedOut;
    facts.portsPresent = snapshot.midiEnumCompleted && !snapshot.midiEnumTimedOut
        && snapshot.mt4InNeedleFound && snapshot.mt4OutNeedleFound;
    facts.sessionOk = snapshot.bridgeProcessRunning && facts.portsPresent
        && !facts.windowsMidiStuck;
    return facts;
}

bool companionRestartEnabled(const CompanionStatusFacts& /*facts*/)
{
    return true;
}

bool companionRepairEnabled(const CompanionStatusFacts& facts)
{
    return facts.windowsMidiStuck;
}
