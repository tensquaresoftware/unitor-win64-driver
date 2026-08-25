#include "CompanionBridgeProcess.h"

#include "CompanionRecovery.h"
#include "CompanionWinUtil.h"

#include <tlhelp32.h>
#include <vector>

namespace
{
const DWORD kQueryAccess = PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE;
const DWORD kStopAccess = kQueryAccess | PROCESS_TERMINATE;

bool queryImagePath(HANDLE process, std::wstring& pathOut)
{
    std::wstring buffer(32768, L'\0');
    DWORD size = static_cast<DWORD>(buffer.size());
    if (QueryFullProcessImageNameW(process, 0, buffer.data(), &size) == 0)
    {
        return false;
    }
    pathOut.assign(buffer.c_str(), size);
    return true;
}

bool processMatchesSiblingBridge(DWORD pid, const std::wstring& siblingPath)
{
    HANDLE process = OpenProcess(kQueryAccess, FALSE, pid);
    if (process == nullptr)
    {
        return false;
    }
    std::wstring image;
    const bool ok = queryImagePath(process, image) && pathsEqualIgnoreCase(image, siblingPath);
    CloseHandle(process);
    return ok;
}

bool collectSiblingBridgePids(const std::wstring& siblingPath, std::vector<DWORD>& pidsOut)
{
    pidsOut.clear();
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
        return false;
    }
    PROCESSENTRY32W entry = {};
    entry.dwSize = sizeof(entry);
    if (!Process32FirstW(snapshot, &entry))
    {
        CloseHandle(snapshot);
        return false;
    }
    do
    {
        if (_wcsicmp(entry.szExeFile, kCompanionBridgeExeName) != 0)
        {
            continue;
        }
        if (processMatchesSiblingBridge(entry.th32ProcessID, siblingPath))
        {
            pidsOut.push_back(entry.th32ProcessID);
        }
    } while (Process32NextW(snapshot, &entry));
    CloseHandle(snapshot);
    return true;
}

bool ignoreCtrlInThisProcess()
{
    return SetConsoleCtrlHandler(nullptr, TRUE) != 0;
}

void restoreCtrlInThisProcess()
{
    SetConsoleCtrlHandler(nullptr, FALSE);
}

bool sendCtrlC(DWORD pid)
{
    if (AttachConsole(pid) == 0)
    {
        return false;
    }
    if (!ignoreCtrlInThisProcess())
    {
        FreeConsole();
        return false;
    }
    const BOOL sent = GenerateConsoleCtrlEvent(CTRL_C_EVENT, 0);
    FreeConsole();
    restoreCtrlInThisProcess();
    return sent != 0;
}

bool waitThenTerminate(HANDLE process)
{
    if (WaitForSingleObject(process, kBridgeStopGraceMs) == WAIT_OBJECT_0)
    {
        return true;
    }
    TerminateProcess(process, 1);
    return WaitForSingleObject(process, kBridgeStopTermMs) == WAIT_OBJECT_0;
}

bool stopOneBridgePid(DWORD pid, const std::wstring& siblingPath)
{
    HANDLE process = OpenProcess(kStopAccess, FALSE, pid);
    if (process == nullptr)
    {
        return GetLastError() == ERROR_INVALID_PARAMETER;
    }
    std::wstring image;
    if (!queryImagePath(process, image))
    {
        CloseHandle(process);
        return false;
    }
    if (!pathsEqualIgnoreCase(image, siblingPath))
    {
        CloseHandle(process);
        return true;
    }
    sendCtrlC(pid);
    const bool stopped = waitThenTerminate(process);
    CloseHandle(process);
    return stopped;
}
} // namespace

bool siblingBridgeIsRunning()
{
    std::wstring sibling;
    std::string error;
    if (!resolveSiblingBridgePath(sibling, error))
    {
        return false;
    }
    std::vector<DWORD> pids;
    if (!collectSiblingBridgePids(sibling, pids))
    {
        return false;
    }
    return !pids.empty();
}

bool stopSiblingBridgeProcesses(std::string& errorOut)
{
    std::wstring sibling;
    if (!resolveSiblingBridgePath(sibling, errorOut))
    {
        errorOut.clear();
        return true;
    }
    std::vector<DWORD> pids;
    if (!collectSiblingBridgePids(sibling, pids))
    {
        errorOut = kRestartStopFailedMessage;
        return false;
    }
    for (const DWORD pid : pids)
    {
        if (!stopOneBridgePid(pid, sibling))
        {
            errorOut = kRestartStopFailedMessage;
            return false;
        }
    }
    errorOut.clear();
    return true;
}

bool startOneSiblingWmsSession(std::string& errorOut)
{
    std::wstring sibling;
    if (!resolveSiblingBridgePath(sibling, errorOut))
    {
        return false;
    }
    std::wstring command = L"\"";
    command += sibling;
    command += L"\" ";
    command += utf8ToWide(kCompanionRestartArgs);
    std::vector<wchar_t> mutableCmd(command.begin(), command.end());
    mutableCmd.push_back(L'\0');
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION info = {};
    const BOOL created = CreateProcessW(
        sibling.c_str(),
        mutableCmd.data(),
        nullptr,
        nullptr,
        FALSE,
        CREATE_NEW_CONSOLE | CREATE_NEW_PROCESS_GROUP,
        nullptr,
        nullptr,
        &startup,
        &info);
    if (created == 0)
    {
        errorOut = kRestartStartFailedMessage;
        return false;
    }
    CloseHandle(info.hThread);
    CloseHandle(info.hProcess);
    errorOut.clear();
    return true;
}
