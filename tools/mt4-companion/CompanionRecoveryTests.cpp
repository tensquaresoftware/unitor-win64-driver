#include <catch2/catch_test_macros.hpp>

#include "CompanionRecovery.h"

#include <string>

namespace
{
class FakeSessionHost : public CompanionSessionHost
{
public:
    bool stopOk = true;
    bool startOk = true;
    int stopCalls = 0;
    int startCalls = 0;
    int registerCalls = 0;
    std::string lastStartError;
    std::string forcedStopError;
    std::string forcedStartError;

    bool stopRunningBridge(std::string& errorOut) override
    {
        ++stopCalls;
        if (!stopOk)
        {
            errorOut = forcedStopError.empty() ? kRestartStopFailedMessage : forcedStopError;
            return false;
        }
        errorOut.clear();
        return true;
    }

    bool startOneWmsSession(std::string& errorOut) override
    {
        ++startCalls;
        lastStartError = kCompanionRestartArgs;
        if (!startOk)
        {
            errorOut = forcedStartError.empty() ? kRestartStartFailedMessage : forcedStartError;
            return false;
        }
        errorOut.clear();
        return true;
    }
};

class FakeMidiRepair : public CompanionMidiRepair
{
public:
    int resetCalls = 0;
    bool cancel = false;
    bool fail = false;

    bool requestOneShotReset(std::string& errorOut) override
    {
        ++resetCalls;
        if (cancel)
        {
            errorOut = kRepairCancelledMessage;
            return false;
        }
        if (fail)
        {
            errorOut = kRepairFailedMessage;
            return false;
        }
        errorOut.clear();
        return true;
    }

    bool wasElevationCancelled() const override
    {
        return cancel;
    }
};
} // namespace

TEST_CASE("Restart: stop then exactly one WMS start-session", "[companion][matrix]")
{
    FakeSessionHost host;
    std::string error;
    REQUIRE(restartBridgeOnce(host, error) == CompanionRestartOutcome::Succeeded);
    REQUIRE(host.stopCalls == 1);
    REQUIRE(host.startCalls == 1);
    REQUIRE(host.registerCalls == 0);
    REQUIRE(std::string(kCompanionRestartArgs) == "--start-session --midi-backend=wms");
    REQUIRE(companionRestartArgsAreRescueOnly());
    REQUIRE(error.empty());
}

TEST_CASE("Restart: stop failure does not start another Bridge", "[companion][matrix]")
{
    FakeSessionHost host;
    host.stopOk = false;
    std::string error;
    REQUIRE(restartBridgeOnce(host, error) == CompanionRestartOutcome::StopFailed);
    REQUIRE(host.stopCalls == 1);
    REQUIRE(host.startCalls == 0);
    REQUIRE(error == kRestartStopFailedMessage);
    REQUIRE_FALSE(companionShouldRefreshAfterRestart(CompanionRestartOutcome::StopFailed));
}

TEST_CASE("Repair MIDI: one-shot success then no extra reset", "[companion][matrix]")
{
    FakeMidiRepair repair;
    std::string error;
    REQUIRE(repairWindowsMidiOnce(repair, error) == CompanionRepairOutcome::Succeeded);
    REQUIRE(repair.resetCalls == 1);
    REQUIRE(error.empty());
}

TEST_CASE("Repair MIDI: UAC declined is honest and not retried", "[companion][matrix]")
{
    FakeMidiRepair repair;
    repair.cancel = true;
    std::string error;
    REQUIRE(
        repairWindowsMidiOnce(repair, error) == CompanionRepairOutcome::ElevationCancelled);
    REQUIRE(repair.resetCalls == 1);
    REQUIRE(error == kRepairCancelledMessage);
}

TEST_CASE("USB reminder copy is unplug/replug plus DAW rescan", "[companion][matrix]")
{
    const std::string text = kUsbReminderText;
    REQUIRE(text.find("Unplug") != std::string::npos);
    REQUIRE(text.find("plug it back in") != std::string::npos);
    REQUIRE(text.find("Rescan MIDI") != std::string::npos);
    REQUIRE(text.find("not the unplug/replug fix") != std::string::npos);
    CompanionUsbFact absent;
    absent.probed = true;
    absent.present = false;
    REQUIRE(usbReminderShouldLead(absent));
    CompanionUsbFact present;
    present.probed = true;
    present.present = true;
    REQUIRE_FALSE(usbReminderShouldLead(present));
}

TEST_CASE("Restart: start failure after stop does not retry", "[companion][matrix]")
{
    FakeSessionHost host;
    host.startOk = false;
    std::string error;
    REQUIRE(restartBridgeOnce(host, error) == CompanionRestartOutcome::StartFailed);
    REQUIRE(host.stopCalls == 1);
    REQUIRE(host.startCalls == 1);
    REQUIRE(error == kRestartStartFailedMessage);
    REQUIRE(companionShouldRefreshAfterRestart(CompanionRestartOutcome::StartFailed));
}

TEST_CASE("Repair MIDI: non-UAC failure is Failed once", "[companion][matrix]")
{
    FakeMidiRepair repair;
    repair.fail = true;
    std::string error;
    REQUIRE(repairWindowsMidiOnce(repair, error) == CompanionRepairOutcome::Failed);
    REQUIRE(repair.resetCalls == 1);
    REQUIRE(error == kRepairFailedMessage);
}

TEST_CASE("Posted action text keeps helper errors and skips refresh on fail", "[companion][matrix]")
{
    REQUIRE(
        companionPostedActionText(true, "", kRestartSuccessMessage) == kRestartSuccessMessage);
    REQUIRE(
        companionPostedActionText(false, kRestartStopFailedMessage, kRestartSuccessMessage)
        == kRestartStopFailedMessage);
    REQUIRE(
        companionPostedActionText(false, kRepairCancelledMessage, kRepairSuccessMessage)
        == kRepairCancelledMessage);
    REQUIRE(companionShouldRefreshAfterAction(true));
    REQUIRE_FALSE(companionShouldRefreshAfterAction(false));
    REQUIRE(companionShouldRefreshAfterRestart(CompanionRestartOutcome::Succeeded));
}

TEST_CASE("Auto-Start present: companion does not register a second host", "[companion][matrix]")
{
    REQUIRE_FALSE(kCompanionRegistersAutoStart);
    REQUIRE(std::string(kCompanionAutoStartTaskName) == "UnitorMt4BridgeAutoStart");
    REQUIRE(companionRestartArgsAreRescueOnly());
    FakeSessionHost host;
    std::string error;
    REQUIRE(restartBridgeOnce(host, error) == CompanionRestartOutcome::Succeeded);
    REQUIRE(host.registerCalls == 0);
    REQUIRE(host.startCalls == 1);
}
