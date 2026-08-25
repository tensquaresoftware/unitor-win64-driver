#pragma once

#include <string>

inline constexpr bool kCompanionLogonDefaultOn = true;
inline constexpr wchar_t kCompanionTrayFlag[] = L"--tray";
inline constexpr wchar_t kCompanionRegisterLogonFlag[] = L"--register-logon";
inline constexpr wchar_t kCompanionUnregisterLogonFlag[] = L"--unregister-logon";
inline constexpr wchar_t kCompanionLogonRunValueName[] = L"UnitorMt4Companion";
inline constexpr wchar_t kCompanionLogonPrefSubkey[] =
    L"Software\\Ten Square Software\\Unitor MT4 Companion";
inline constexpr wchar_t kCompanionLogonPrefValueName[] = L"StartWithWindows";

bool companionLogonWantedFromPref(bool prefExists, unsigned value);
bool buildCompanionTrayCommand(
    const std::wstring& exeWide,
    std::wstring& commandOut,
    std::string& errorOut);
bool companionLogonIsEnabled();
bool applyCompanionLogonWanted(bool wanted, std::string& errorOut);
bool syncCompanionLogonRegistration(std::string& errorOut);
bool companionShouldForwardShow(bool trayLaunch);
inline bool companionShouldQuitOnClose(bool trayAdded)
{
    return !trayAdded;
}

enum class CompanionLogonPrefFailAction
{
    DeleteRun,
    RestoreRun
};

inline CompanionLogonPrefFailAction companionLogonPrefFailAction(bool wanted)
{
    return wanted ? CompanionLogonPrefFailAction::DeleteRun
                  : CompanionLogonPrefFailAction::RestoreRun;
}

int companionGuiShowCommand(int showCmd, bool trayLaunch);
int runCompanionLogonRegisterCommand();
int runCompanionLogonUnregisterCommand();
