#pragma once

#include "CompanionRecovery.h"

class Win32CompanionSessionHost : public CompanionSessionHost
{
public:
    bool stopRunningBridge(std::string& errorOut) override;
    bool startOneWmsSession(std::string& errorOut) override;
};

class Win32CompanionMidiRepair : public CompanionMidiRepair
{
public:
    bool requestOneShotReset(std::string& errorOut) override;
    bool wasElevationCancelled() const override;

private:
    bool cancelled_ = false;
};
