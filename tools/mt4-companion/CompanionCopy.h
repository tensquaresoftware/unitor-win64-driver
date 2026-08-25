#pragma once

#include "CompanionRecovery.h"
#include "CompanionStatus.h"

#include <string>

enum class CompanionSessionDisplay
{
    Ok,
    Failed,
    Incomplete
};

CompanionSessionDisplay companionSessionDisplay(const CompanionStatusFacts& facts);
std::string formatBridgeSessionLabel(const CompanionStatusFacts& facts);
std::string formatWindowsMidiServicesLabel(
    const CompanionStatusFacts& facts,
    const CompanionProbeSnapshot& snapshot);
std::string formatMidiPortsLabel(const CompanionProbeSnapshot& snapshot);
std::string formatUsbCableLabel(const CompanionUsbFact& usb);
std::string formatCompanionFactsBlock(
    const CompanionStatusFacts& facts,
    const CompanionProbeSnapshot& probe,
    const CompanionUsbFact& usb);
std::string formatCompanionActivity(const char* detail);
std::string formatCompanionNote(
    const CompanionStatusFacts& facts,
    const CompanionUsbFact& usb,
    const char* activityDetail);
const char* companionActivityAfterSnapshot(bool logonSyncFailed, const char* preservedUtf8);

inline constexpr const char* kCompanionActivityReady = "Ready";
inline constexpr const char* kCompanionActivityChecking = "Checking session and MIDI...";
inline constexpr const char* kCompanionActivityRestarting = "Restarting the Bridge session...";
inline constexpr const char* kCompanionActivityRepairing = "Repairing Windows MIDI...";
inline constexpr const char* kCompanionActivityUpdateFailed = "Could not update the window.";
inline constexpr const char* kCompanionNotePrefix = "Note: ";
inline constexpr const char* kCompanionNoteHealthy = "Your MT4 is ready to use, enjoy!";
inline constexpr const char* kCompanionNoteWait = "Please wait.";
inline constexpr const char* kCompanionStartWithWindowsLabel = "Start with Windows";
inline constexpr const char* kCompanionActivityLogonFailed = "Could not save Start with Windows.";
