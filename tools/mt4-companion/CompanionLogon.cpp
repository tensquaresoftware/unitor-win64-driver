#include "CompanionLogon.h"

#include "CompanionWinUtil.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace
{
const wchar_t kRunKeyPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";

bool openHkcuRunKey(HKEY* keyOut, std::string& errorOut)
{
    const LONG status = RegOpenKeyExW(
        HKEY_CURRENT_USER, kRunKeyPath, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, keyOut);
    if (status != ERROR_SUCCESS)
    {
        errorOut = "Failed to open HKCU Run key for Companion logon";
        return false;
    }
    return true;
}

bool openLogonPrefKey(bool create, HKEY* keyOut, std::string& errorOut)
{
    LONG status = ERROR_SUCCESS;
    if (create)
    {
        status = RegCreateKeyExW(
            HKEY_CURRENT_USER,
            kCompanionLogonPrefSubkey,
            0,
            nullptr,
            0,
            KEY_SET_VALUE | KEY_QUERY_VALUE,
            nullptr,
            keyOut,
            nullptr);
    }
    else
    {
        status = RegOpenKeyExW(
            HKEY_CURRENT_USER,
            kCompanionLogonPrefSubkey,
            0,
            KEY_SET_VALUE | KEY_QUERY_VALUE,
            keyOut);
    }
    if (status == ERROR_FILE_NOT_FOUND || status == ERROR_PATH_NOT_FOUND)
    {
        *keyOut = nullptr;
        return true;
    }
    if (status != ERROR_SUCCESS)
    {
        errorOut = "Failed to open Companion Start with Windows preference";
        return false;
    }
    return true;
}

bool writeLogonPref(bool wanted, std::string& errorOut)
{
    HKEY key = nullptr;
    if (!openLogonPrefKey(true, &key, errorOut) || key == nullptr)
    {
        if (errorOut.empty())
        {
            errorOut = "Failed to create Companion Start with Windows preference";
        }
        return false;
    }
    const DWORD value = wanted ? 1u : 0u;
    const LONG status = RegSetValueExW(
        key,
        kCompanionLogonPrefValueName,
        0,
        REG_DWORD,
        reinterpret_cast<const BYTE*>(&value),
        sizeof(value));
    RegCloseKey(key);
    if (status != ERROR_SUCCESS)
    {
        errorOut = "Failed to save Start with Windows";
        return false;
    }
    return true;
}

bool writeLogonRun(const std::wstring& exeWide, std::string& errorOut)
{
    std::wstring command;
    if (!buildCompanionTrayCommand(exeWide, command, errorOut))
    {
        return false;
    }
    HKEY key = nullptr;
    if (!openHkcuRunKey(&key, errorOut))
    {
        return false;
    }
    const LONG status = RegSetValueExW(
        key,
        kCompanionLogonRunValueName,
        0,
        REG_SZ,
        reinterpret_cast<const BYTE*>(command.c_str()),
        static_cast<DWORD>((command.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(key);
    if (status != ERROR_SUCCESS)
    {
        errorOut = "Failed to write Companion logon command";
        return false;
    }
    return true;
}

bool deleteLogonRun(std::string& errorOut)
{
    HKEY key = nullptr;
    if (!openHkcuRunKey(&key, errorOut))
    {
        return false;
    }
    const LONG status = RegDeleteValueW(key, kCompanionLogonRunValueName);
    RegCloseKey(key);
    if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND)
    {
        errorOut = "Failed to remove Companion logon command";
        return false;
    }
    return true;
}

bool readLogonPref(bool& existsOut, unsigned& valueOut, std::string& errorOut)
{
    existsOut = false;
    valueOut = 0;
    HKEY key = nullptr;
    if (!openLogonPrefKey(false, &key, errorOut))
    {
        return false;
    }
    if (key == nullptr)
    {
        return true;
    }
    DWORD data = 0;
    DWORD size = sizeof(data);
    DWORD type = 0;
    const LONG status = RegQueryValueExW(
        key, kCompanionLogonPrefValueName, nullptr, &type, reinterpret_cast<LPBYTE>(&data), &size);
    RegCloseKey(key);
    if (status == ERROR_FILE_NOT_FOUND)
    {
        return true;
    }
    if (status != ERROR_SUCCESS || type != REG_DWORD)
    {
        errorOut = "Failed to read Start with Windows";
        return false;
    }
    existsOut = true;
    valueOut = data;
    return true;
}
} // namespace

bool companionLogonWantedFromPref(bool prefExists, unsigned value)
{
    if (!prefExists)
    {
        return kCompanionLogonDefaultOn;
    }
    return value != 0;
}

bool buildCompanionTrayCommand(
    const std::wstring& exeWide,
    std::wstring& commandOut,
    std::string& errorOut)
{
    if (exeWide.find(L'"') != std::wstring::npos)
    {
        errorOut = "Companion path contains a double-quote; cannot write HKCU Run";
        return false;
    }
    commandOut = L"\"";
    commandOut += exeWide;
    commandOut += L"\" ";
    commandOut += kCompanionTrayFlag;
    return true;
}

bool companionLogonIsEnabled()
{
    bool exists = false;
    unsigned value = 0;
    std::string error;
    if (!readLogonPref(exists, value, error))
    {
        return kCompanionLogonDefaultOn;
    }
    return companionLogonWantedFromPref(exists, value);
}

bool applyCompanionLogonWanted(bool wanted, std::string& errorOut)
{
    std::wstring exe;
    if (!resolveSelfExecutablePath(exe, errorOut))
    {
        return false;
    }
    if (wanted)
    {
        if (!writeLogonRun(exe, errorOut))
        {
            return false;
        }
        if (!writeLogonPref(true, errorOut))
        {
            std::string ignored;
            if (companionLogonPrefFailAction(true) == CompanionLogonPrefFailAction::DeleteRun)
            {
                deleteLogonRun(ignored);
            }
            return false;
        }
        return true;
    }
    if (!deleteLogonRun(errorOut))
    {
        return false;
    }
    if (!writeLogonPref(false, errorOut))
    {
        std::string ignored;
        if (companionLogonPrefFailAction(false) == CompanionLogonPrefFailAction::RestoreRun)
        {
            writeLogonRun(exe, ignored);
        }
        return false;
    }
    return true;
}

bool companionShouldForwardShow(bool trayLaunch)
{
    return !trayLaunch;
}

int companionGuiShowCommand(int showCmd, bool trayLaunch)
{
    return trayLaunch ? SW_HIDE : showCmd;
}

bool syncCompanionLogonRegistration(std::string& errorOut)
{
    return applyCompanionLogonWanted(companionLogonIsEnabled(), errorOut);
}

int runCompanionLogonRegisterCommand()
{
    std::string error;
    return applyCompanionLogonWanted(true, error) ? 0 : 1;
}

int runCompanionLogonUnregisterCommand()
{
    std::string error;
    return applyCompanionLogonWanted(false, error) ? 0 : 1;
}
