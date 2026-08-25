#include <catch2/catch_test_macros.hpp>

#include "CompanionCopy.h"
#include "CompanionLogon.h"
#include "CompanionRecovery.h"
#include "CompanionWinUtil.h"

#include <string>

TEST_CASE("Companion logon is not Bridge Auto-Start", "[companion][logon]")
{
    REQUIRE_FALSE(kCompanionRegistersAutoStart);
    REQUIRE(std::wstring(kCompanionLogonRunValueName) != L"UnitorMt4BridgeAutoStart");
    REQUIRE(std::wstring(kCompanionTrayFlag) == L"--tray");
    REQUIRE(std::string(kCompanionStartWithWindowsLabel) == "Start with Windows");
    REQUIRE(kCompanionLogonDefaultOn);
}

TEST_CASE("Tray command quotes the companion path and uses --tray", "[companion][logon]")
{
    std::wstring command;
    std::string error;
    const std::wstring exe =
        L"C:\\Program Files\\Ten Square Software\\Unitor MT4 Bridge\\Mt4Companion.exe";
    REQUIRE(buildCompanionTrayCommand(exe, command, error));
    REQUIRE(command == L"\"" + exe + L"\" --tray");
    REQUIRE(command.find(L"--auto-session") == std::wstring::npos);
    REQUIRE(error.empty());
}

TEST_CASE("Tray command rejects a double-quote in the path", "[companion][logon]")
{
    std::wstring command;
    std::string error;
    REQUIRE_FALSE(buildCompanionTrayCommand(L"C:\\bad\"path\\Mt4Companion.exe", command, error));
    REQUIRE_FALSE(error.empty());
}

TEST_CASE("Missing Start with Windows preference defaults on", "[companion][logon]")
{
    REQUIRE(companionLogonWantedFromPref(false, 0));
    REQUIRE_FALSE(companionLogonWantedFromPref(true, 0));
    REQUIRE(companionLogonWantedFromPref(true, 1));
}

TEST_CASE("Tray launch hides first window and skips forward-show", "[companion][logon]")
{
    REQUIRE(companionShouldForwardShow(false));
    REQUIRE_FALSE(companionShouldForwardShow(true));
    REQUIRE(companionGuiShowCommand(5, false) == 5);
    REQUIRE(companionGuiShowCommand(5, true) != 5);
    REQUIRE(commandHasFlag(L"Mt4Companion.exe --tray", kCompanionTrayFlag));
    REQUIRE_FALSE(commandHasFlag(L"Mt4Companion.exe", kCompanionTrayFlag));
}

TEST_CASE("Close quits when the notification-area icon was not added", "[companion][logon]")
{
    REQUIRE(companionShouldQuitOnClose(false));
    REQUIRE_FALSE(companionShouldQuitOnClose(true));
}

TEST_CASE("Start with Windows pref-fail restores Run on disable", "[companion][logon]")
{
    REQUIRE(companionLogonPrefFailAction(true) == CompanionLogonPrefFailAction::DeleteRun);
    REQUIRE(companionLogonPrefFailAction(false) == CompanionLogonPrefFailAction::RestoreRun);
}
