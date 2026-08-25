#pragma once

#include "CompanionStatus.h"

#include <string>

inline constexpr const char* kCompanionProductName = "Unitor MT4 Companion";
inline constexpr const char* kCompanionRestartArgs = "--start-session --midi-backend=wms";
inline constexpr wchar_t kCompanionBridgeExeName[] = L"Bridge.exe";
inline constexpr int kMidiEnumTimeoutSeconds = 20;

inline constexpr bool kCompanionRegistersAutoStart = false;
inline constexpr const char* kCompanionAutoStartTaskName = "UnitorMt4BridgeAutoStart";

inline constexpr const char* kUsbReminderText =
    "Unplug the MT4 USB cable, then plug it back in. Rescan MIDI in your DAW. "
    "A Windows reboot is not the unplug/replug fix.";

inline constexpr const char* kRestartStopFailedMessage =
    "Could not stop the running Bridge. Another session was not started.";
inline constexpr const char* kRestartStartFailedMessage =
    "Could not start the Bridge session.";
inline constexpr const char* kRepairCancelledMessage =
    "Windows MIDI repair was cancelled. The companion stayed without Administrator rights.";
inline constexpr const char* kRepairFailedMessage = "Windows MIDI repair failed.";
inline constexpr const char* kRestartSuccessMessage = "Session restart requested.";
inline constexpr const char* kRepairSuccessMessage = "Windows MIDI repair finished.";

class CompanionSessionHost
{
public:
    virtual ~CompanionSessionHost() = default;
    virtual bool stopRunningBridge(std::string& errorOut) = 0;
    virtual bool startOneWmsSession(std::string& errorOut) = 0;
};

class CompanionMidiRepair
{
public:
    virtual ~CompanionMidiRepair() = default;
    virtual bool requestOneShotReset(std::string& errorOut) = 0;
    virtual bool wasElevationCancelled() const = 0;
};

enum class CompanionRepairOutcome
{
    Succeeded,
    ElevationCancelled,
    Failed,
};

enum class CompanionRestartOutcome
{
    Succeeded,
    StopFailed,
    StartFailed,
};

struct CompanionUsbFact
{
    bool present = false;
    bool probed = false;
};

CompanionRestartOutcome restartBridgeOnce(
    CompanionSessionHost& host,
    std::string& errorOut);
CompanionRepairOutcome repairWindowsMidiOnce(
    CompanionMidiRepair& repair,
    std::string& errorOut);
bool usbReminderShouldLead(const CompanionUsbFact& usb);
bool companionRestartArgsAreRescueOnly();
std::string companionPostedActionText(
    bool success,
    const std::string& error,
    const char* successText);
bool companionShouldRefreshAfterAction(bool success);
bool companionShouldRefreshAfterRestart(CompanionRestartOutcome outcome);
