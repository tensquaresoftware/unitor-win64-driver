#include <catch2/catch_test_macros.hpp>

#include "CompanionPorts.h"
#include "CompanionRecovery.h"
#include "CompanionStatus.h"

TEST_CASE("Session healthy: OK plus ports, MIDI stuck off", "[companion][matrix]")
{
    CompanionProbeSnapshot snapshot;
    snapshot.bridgeProcessRunning = true;
    snapshot.midiEnumCompleted = true;
    snapshot.mt4InNeedleFound = true;
    snapshot.mt4OutNeedleFound = true;
    const CompanionStatusFacts facts = classifyCompanionStatus(snapshot);
    REQUIRE(facts.sessionOk);
    REQUIRE_FALSE(facts.sessionFailed);
    REQUIRE_FALSE(facts.windowsMidiStuck);
    REQUIRE(facts.portsPresent);
    REQUIRE(companionRestartEnabled(facts));
    REQUIRE_FALSE(companionRepairEnabled(facts));
}

TEST_CASE("Session dead: failed when no Bridge process", "[companion][matrix]")
{
    CompanionProbeSnapshot snapshot;
    snapshot.bridgeProcessRunning = false;
    snapshot.midiEnumCompleted = true;
    snapshot.mt4InNeedleFound = true;
    snapshot.mt4OutNeedleFound = true;
    const CompanionStatusFacts facts = classifyCompanionStatus(snapshot);
    REQUIRE(facts.sessionFailed);
    REQUIRE_FALSE(facts.sessionOk);
    REQUIRE(facts.portsPresent);
    REQUIRE_FALSE(facts.windowsMidiStuck);
    REQUIRE(companionRestartEnabled(facts));
}

TEST_CASE("MIDI stuck: enum timeout is not midisrv-process health", "[companion][matrix]")
{
    CompanionProbeSnapshot snapshot;
    snapshot.bridgeProcessRunning = true;
    snapshot.midiEnumTimedOut = true;
    applyMidiEnumOutcome(true, {"MT4 In 1", "MT4 Out 1"}, snapshot);
    const CompanionStatusFacts facts = classifyCompanionStatus(snapshot);
    REQUIRE(facts.windowsMidiStuck);
    REQUIRE_FALSE(facts.sessionOk);
    REQUIRE_FALSE(facts.portsPresent);
    REQUIRE(companionRepairEnabled(facts));
    REQUIRE(companionRestartEnabled(facts));
}

TEST_CASE("Ports absent: enum finished with no MT4 In/Out needles", "[companion][matrix]")
{
    CompanionProbeSnapshot snapshot;
    snapshot.bridgeProcessRunning = true;
    applyMidiEnumOutcome(false, {"loopMIDI Port", "Microsoft GS Wavetable"}, snapshot);
    const CompanionStatusFacts facts = classifyCompanionStatus(snapshot);
    REQUIRE_FALSE(facts.portsPresent);
    REQUIRE_FALSE(facts.sessionOk);
    REQUIRE_FALSE(facts.sessionFailed);
    REQUIRE_FALSE(facts.windowsMidiStuck);
}

TEST_CASE("MT4 port needles match unit one and later ordinals", "[companion]")
{
    REQUIRE(nameHasMt4InNeedle("MT4 In 1"));
    REQUIRE(nameHasMt4OutNeedle("MT4 Out 4"));
    REQUIRE(nameHasMt4InNeedle("MT4 #2 In 1"));
    REQUIRE(nameHasMt4OutNeedle("MT4 #3 Out 2"));
    REQUIRE_FALSE(nameHasMt4InNeedle("MT4 Out 1"));
    REQUIRE_FALSE(nameHasMt4OutNeedle("Some In 1"));
}
