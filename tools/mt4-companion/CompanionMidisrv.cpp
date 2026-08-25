#include "CompanionMidisrv.h"

#include "CompanionRecovery.h"
#include "CompanionWinUtil.h"

#include <shellapi.h>
#include <tlhelp32.h>

namespace
{
const wchar_t kMidisrvServiceName[] = L"midisrv";
const DWORD kServiceWaitMs = 15000;
const DWORD kServicePollMs = 200;

struct ServiceHandle
{
    SC_HANDLE value = nullptr;

    ~ServiceHandle()
    {
        if (value != nullptr)
        {
            CloseServiceHandle(value);
        }
    }
};

bool waitForServiceState(SC_HANDLE service, DWORD desired)
{
    const ULONGLONG deadline = GetTickCount64() + kServiceWaitMs;
    SERVICE_STATUS_PROCESS status = {};
    DWORD needed = 0;
    while (GetTickCount64() < deadline)
    {
        if (QueryServiceStatusEx(
                service,
                SC_STATUS_PROCESS_INFO,
                reinterpret_cast<LPBYTE>(&status),
                sizeof(status),
                &needed)
            == 0)
        {
            return false;
        }
        if (status.dwCurrentState == desired)
        {
            return true;
        }
        Sleep(kServicePollMs);
    }
    return false;
}

bool restartViaServiceControl(SC_HANDLE service)
{
    SERVICE_STATUS status = {};
    ControlService(service, SERVICE_CONTROL_STOP, &status);
    if (!waitForServiceState(service, SERVICE_STOPPED))
    {
        return false;
    }
    if (StartServiceW(service, 0, nullptr) == 0 && GetLastError() != ERROR_SERVICE_ALREADY_RUNNING)
    {
        return false;
    }
    return waitForServiceState(service, SERVICE_RUNNING);
}

bool waitForProcessExit(HANDLE process)
{
    return WaitForSingleObject(process, kServiceWaitMs) == WAIT_OBJECT_0;
}

bool terminateOneMidisrv(DWORD pid)
{
    HANDLE process = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, pid);
    if (process == nullptr)
    {
        return GetLastError() == ERROR_INVALID_PARAMETER;
    }
    TerminateProcess(process, 1);
    const bool gone = waitForProcessExit(process);
    CloseHandle(process);
    return gone;
}

bool isMidisrvImage(const wchar_t* exeFile)
{
    return _wcsicmp(exeFile, L"midisrv.exe") == 0 || _wcsicmp(exeFile, L"MidiSrv.exe") == 0;
}

bool terminateMidisrvProcesses()
{
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    PROCESSENTRY32W entry = {};
    entry.dwSize = sizeof(entry);
    bool allGone = true;
    if (Process32FirstW(snapshot, &entry))
    {
        do
        {
            if (!isMidisrvImage(entry.szExeFile))
            {
                continue;
            }
            if (!terminateOneMidisrv(entry.th32ProcessID))
            {
                allGone = false;
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return allGone;
}

bool startMidisrvService(SC_HANDLE service)
{
    if (StartServiceW(service, 0, nullptr) == 0)
    {
        return false;
    }
    return waitForServiceState(service, SERVICE_RUNNING);
}

bool currentProcessIsElevated()
{
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token) == 0)
    {
        return false;
    }
    TOKEN_ELEVATION elevation = {};
    DWORD needed = 0;
    const BOOL ok = GetTokenInformation(
        token, TokenElevation, &elevation, sizeof(elevation), &needed);
    CloseHandle(token);
    return ok != 0 && elevation.TokenIsElevated != 0;
}

int applyMidisrvResetOnce()
{
    ServiceHandle manager;
    manager.value = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (manager.value == nullptr)
    {
        return 1;
    }
    ServiceHandle service;
    service.value = OpenServiceW(
        manager.value,
        kMidisrvServiceName,
        SERVICE_STOP | SERVICE_START | SERVICE_QUERY_STATUS);
    if (service.value == nullptr)
    {
        return 1;
    }
    if (restartViaServiceControl(service.value))
    {
        return 0;
    }
    if (!terminateMidisrvProcesses())
    {
        return 1;
    }
    return startMidisrvService(service.value) ? 0 : 1;
}

bool waitElevatedRepairProcess(HANDLE process, std::string& errorOut)
{
    const DWORD wait = WaitForSingleObject(process, 60000);
    if (wait != WAIT_OBJECT_0)
    {
        TerminateProcess(process, 1);
        CloseHandle(process);
        errorOut = kRepairFailedMessage;
        return false;
    }
    DWORD code = 1;
    GetExitCodeProcess(process, &code);
    CloseHandle(process);
    if (code == 0)
    {
        errorOut.clear();
        return true;
    }
    errorOut = kRepairFailedMessage;
    return false;
}

bool launchElevatedRepair(std::string& errorOut, bool& cancelledOut)
{
    cancelledOut = false;
    std::wstring self;
    if (!resolveSelfExecutablePath(self, errorOut))
    {
        return false;
    }
    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOCLOSEPROCESS;
    info.lpVerb = L"runas";
    info.lpFile = self.c_str();
    info.lpParameters = kCompanionRepairFlag;
    info.nShow = SW_HIDE;
    if (ShellExecuteExW(&info) == 0)
    {
        cancelledOut = GetLastError() == ERROR_CANCELLED;
        errorOut = cancelledOut ? kRepairCancelledMessage : kRepairFailedMessage;
        return false;
    }
    if (info.hProcess == nullptr)
    {
        errorOut = kRepairFailedMessage;
        return false;
    }
    return waitElevatedRepairProcess(info.hProcess, errorOut);
}
} // namespace

int runElevatedMidisrvReset()
{
    return applyMidisrvResetOnce();
}

bool requestMidisrvResetWithUac(std::string& errorOut, bool& cancelledOut)
{
    cancelledOut = false;
    if (applyMidisrvResetOnce() == 0)
    {
        errorOut.clear();
        return true;
    }
    if (currentProcessIsElevated())
    {
        errorOut = kRepairFailedMessage;
        return false;
    }
    return launchElevatedRepair(errorOut, cancelledOut);
}
