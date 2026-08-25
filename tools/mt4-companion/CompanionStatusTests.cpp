#include <catch2/catch_test_macros.hpp>

#include "CompanionCopy.h"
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

TEST_CASE("Status copy: one session line and named MIDI ports", "[companion]")
{
    CompanionProbeSnapshot healthy;
    healthy.bridgeProcessRunning = true;
    applyMidiEnumOutcome(false, {"MT4 In 1", "MT4 Out 1", "loopMIDI Port"}, healthy);
    const CompanionStatusFacts okFacts = classifyCompanionStatus(healthy);
    REQUIRE(companionSessionDisplay(okFacts) == CompanionSessionDisplay::Ok);
    REQUIRE(formatBridgeSessionLabel(okFacts) == "Bridge session: OK");
    REQUIRE(formatWindowsMidiServicesLabel(okFacts) == "Windows MIDI Services: OK");
    REQUIRE(formatMidiPortsLabel(healthy)
            == "MIDI ports present:\r\n\xE2\x96\xB8 Inputs: MT4 In 1\r\n\xE2\x96\xB8 Outputs: MT4 Out 1");
    CompanionUsbFact connected;
    connected.probed = true;
    connected.present = true;
    REQUIRE(formatUsbCableLabel(connected) == "MT4 USB: connected");
    REQUIRE(formatCompanionActivity("Ready") == "Companion: Ready");
}

TEST_CASE("Note bar: healthy wait midi stuck and session failed", "[companion]")
{
    CompanionProbeSnapshot healthy;
    healthy.bridgeProcessRunning = true;
    applyMidiEnumOutcome(false, {"MT4 In 1", "MT4 Out 1"}, healthy);
    const CompanionStatusFacts okFacts = classifyCompanionStatus(healthy);
    CompanionUsbFact connected;
    connected.probed = true;
    connected.present = true;
    REQUIRE(
        formatCompanionNote(okFacts, connected, kCompanionActivityReady)
        == std::string(kCompanionNotePrefix) + kCompanionNoteHealthy);
    REQUIRE(
        formatCompanionNote(okFacts, connected, kCompanionActivityChecking)
        == std::string(kCompanionNotePrefix) + kCompanionNoteWait);
    CompanionProbeSnapshot stuck;
    stuck.bridgeProcessRunning = true;
    applyMidiEnumOutcome(true, {}, stuck);
    CompanionUsbFact missing;
    missing.probed = true;
    missing.present = false;
    REQUIRE(formatCompanionNote(classifyCompanionStatus(stuck), connected, kCompanionActivityReady)
                .find("Repair Windows MIDI Service") != std::string::npos);
    CompanionProbeSnapshot dead;
    dead.bridgeProcessRunning = false;
    applyMidiEnumOutcome(false, {"MT4 In 1", "MT4 Out 1"}, dead);
    REQUIRE(formatCompanionNote(classifyCompanionStatus(dead), connected, kCompanionActivityReady)
                .find("Restart Bridge Session") != std::string::npos);
    REQUIRE(formatCompanionNote(okFacts, missing, kCompanionActivityReady).find("Unplug") != std::string::npos);
    REQUIRE(
        formatCompanionNote(okFacts, connected, kRestartStopFailedMessage).find("still open")
        != std::string::npos);
}

TEST_CASE("Status copy: failed incomplete stuck and USB unknown", "[companion]")
{
    CompanionProbeSnapshot dead;
    dead.bridgeProcessRunning = false;
    applyMidiEnumOutcome(false, {"MT4 In 1", "MT4 Out 1"}, dead);
    const CompanionStatusFacts failedFacts = classifyCompanionStatus(dead);
    REQUIRE(companionSessionDisplay(failedFacts) == CompanionSessionDisplay::Failed);
    REQUIRE(formatBridgeSessionLabel(failedFacts) == "Bridge session: Failed");

    CompanionProbeSnapshot incomplete;
    incomplete.bridgeProcessRunning = true;
    applyMidiEnumOutcome(false, {"loopMIDI Port"}, incomplete);
    const CompanionStatusFacts incompleteFacts = classifyCompanionStatus(incomplete);
    REQUIRE(companionSessionDisplay(incompleteFacts) == CompanionSessionDisplay::Incomplete);
    REQUIRE(formatBridgeSessionLabel(incompleteFacts) == "Bridge session: Incomplete");
    REQUIRE(
        formatMidiPortsLabel(incomplete)
        == "MIDI ports present:\r\n\xE2\x96\xB8 Inputs: None\r\n\xE2\x96\xB8 Outputs: None");

    CompanionProbeSnapshot stuck;
    stuck.bridgeProcessRunning = true;
    applyMidiEnumOutcome(true, {"MT4 In 1"}, stuck);
    const CompanionStatusFacts stuckFacts = classifyCompanionStatus(stuck);
    REQUIRE(formatWindowsMidiServicesLabel(stuckFacts) == "Windows MIDI Services: Not responding");
    REQUIRE(
        formatMidiPortsLabel(stuck)
        == "MIDI ports present:\r\n\xE2\x96\xB8 Inputs: unknown\r\n\xE2\x96\xB8 Outputs: unknown");
    CompanionUsbFact missing;
    missing.probed = true;
    missing.present = false;
    const std::string usb = formatUsbCableLabel(missing);
    REQUIRE(usb.find("MT4 USB: not seen.") != std::string::npos);
    REQUIRE(usb.find("Unplug") != std::string::npos);
    CompanionUsbFact unknownUsb;
    REQUIRE(formatUsbCableLabel(unknownUsb) == "MT4 USB: unknown");
}

TEST_CASE("Status copy: Inputs and Outputs bullets with pipe join", "[companion]")
{
    CompanionProbeSnapshot faces;
    applyMidiEnumOutcome(
        false, {"MT4 In 1", "MT4 In 2", "MT4 Out 1", "MT4 Out 2", "MT4 Out 3", "MT4 Out 4"}, faces);
    REQUIRE(
        formatMidiPortsLabel(faces)
        == "MIDI ports present:\r\n\xE2\x96\xB8 Inputs: MT4 In 1 | MT4 In 2\r\n\xE2\x96\xB8 Outputs: MT4 Out 1 | MT4 Out 2 | MT4 Out 3 | MT4 Out 4");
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
