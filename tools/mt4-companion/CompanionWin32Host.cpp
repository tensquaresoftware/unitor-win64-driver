#include "CompanionWin32Host.h"

#include "CompanionBridgeProcess.h"
#include "CompanionMidisrv.h"

bool Win32CompanionSessionHost::stopRunningBridge(std::string& errorOut)
{
    return stopSiblingBridgeProcesses(errorOut);
}

bool Win32CompanionSessionHost::startOneWmsSession(std::string& errorOut)
{
    return startOneSiblingWmsSession(errorOut);
}

bool Win32CompanionMidiRepair::requestOneShotReset(std::string& errorOut)
{
    cancelled_ = false;
    return requestMidisrvResetWithUac(errorOut, cancelled_);
}

bool Win32CompanionMidiRepair::wasElevationCancelled() const
{
    return cancelled_;
}
