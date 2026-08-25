#include "CompanionRecovery.h"

#include <string>

CompanionRestartOutcome restartBridgeOnce(CompanionSessionHost& host, std::string& errorOut)
{
    errorOut.clear();
    if (!host.stopRunningBridge(errorOut))
    {
        if (errorOut.empty())
        {
            errorOut = kRestartStopFailedMessage;
        }
        return CompanionRestartOutcome::StopFailed;
    }
    errorOut.clear();
    if (!host.startOneWmsSession(errorOut))
    {
        if (errorOut.empty())
        {
            errorOut = kRestartStartFailedMessage;
        }
        return CompanionRestartOutcome::StartFailed;
    }
    return CompanionRestartOutcome::Succeeded;
}

CompanionRepairOutcome repairWindowsMidiOnce(
    CompanionMidiRepair& repair,
    std::string& errorOut)
{
    errorOut.clear();
    if (repair.requestOneShotReset(errorOut))
    {
        return CompanionRepairOutcome::Succeeded;
    }
    if (repair.wasElevationCancelled())
    {
        if (errorOut.empty())
        {
            errorOut = kRepairCancelledMessage;
        }
        return CompanionRepairOutcome::ElevationCancelled;
    }
    if (errorOut.empty())
    {
        errorOut = kRepairFailedMessage;
    }
    return CompanionRepairOutcome::Failed;
}

bool usbReminderShouldLead(const CompanionUsbFact& usb)
{
    return usb.probed && !usb.present;
}

bool companionRestartArgsAreRescueOnly()
{
    const std::string args = kCompanionRestartArgs;
    if (args.find("--auto-session") != std::string::npos)
    {
        return false;
    }
    if (args.find("--register-auto-start") != std::string::npos)
    {
        return false;
    }
    if (args.find("--dev-zadig") != std::string::npos)
    {
        return false;
    }
    return args == "--start-session --midi-backend=wms";
}

std::string companionPostedActionText(
    bool success,
    const std::string& error,
    const char* successText)
{
    if (success)
    {
        return successText;
    }
    if (!error.empty())
    {
        return error;
    }
    return kRepairFailedMessage;
}

bool companionShouldRefreshAfterAction(bool success)
{
    return success;
}

bool companionShouldRefreshAfterRestart(CompanionRestartOutcome outcome)
{
    return outcome != CompanionRestartOutcome::StopFailed;
}
