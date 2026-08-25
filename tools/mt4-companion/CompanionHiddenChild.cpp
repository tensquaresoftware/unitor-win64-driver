#include "CompanionHiddenChild.h"

#include "CompanionWinUtil.h"

#include <vector>

namespace
{
struct StdoutPipe
{
    HANDLE read = nullptr;
    HANDLE write = nullptr;

    ~StdoutPipe()
    {
        if (read != nullptr)
        {
            CloseHandle(read);
        }
        if (write != nullptr)
        {
            CloseHandle(write);
        }
    }
};

bool createStdoutPipe(StdoutPipe& pipe, std::string& errorOut)
{
    SECURITY_ATTRIBUTES security = {};
    security.nLength = sizeof(security);
    security.bInheritHandle = TRUE;
    if (CreatePipe(&pipe.read, &pipe.write, &security, 0) == 0)
    {
        errorOut = "CreatePipe failed";
        return false;
    }
    if (SetHandleInformation(pipe.read, HANDLE_FLAG_INHERIT, 0) == 0)
    {
        errorOut = "SetHandleInformation failed";
        return false;
    }
    return true;
}

bool spawnHiddenProcess(
    const CompanionHiddenChild& child,
    HANDLE stdoutWrite,
    PROCESS_INFORMATION& infoOut,
    std::string& errorOut)
{
    std::wstring command = L"\"";
    command += child.exe;
    command += L"\" ";
    command += child.arguments;
    std::vector<wchar_t> mutableCmd(command.begin(), command.end());
    mutableCmd.push_back(L'\0');
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    startup.hStdOutput = stdoutWrite;
    startup.hStdError = stdoutWrite;
    startup.hStdInput = nullptr;
    ZeroMemory(&infoOut, sizeof(infoOut));
    const BOOL created = CreateProcessW(
        child.exe.c_str(),
        mutableCmd.data(),
        nullptr,
        nullptr,
        TRUE,
        CREATE_NO_WINDOW,
        nullptr,
        nullptr,
        &startup,
        &infoOut);
    if (created == 0)
    {
        errorOut = "CreateProcessW failed";
        return false;
    }
    return true;
}

std::string drainPipe(HANDLE readHandle)
{
    std::string text;
    char buffer[512];
    for (;;)
    {
        DWORD got = 0;
        const BOOL ok = ReadFile(readHandle, buffer, sizeof(buffer), &got, nullptr);
        if (ok == 0 || got == 0)
        {
            break;
        }
        text.append(buffer, got);
    }
    return text;
}

void closeProcessHandles(PROCESS_INFORMATION& info)
{
    if (info.hThread != nullptr)
    {
        CloseHandle(info.hThread);
        info.hThread = nullptr;
    }
    if (info.hProcess != nullptr)
    {
        CloseHandle(info.hProcess);
        info.hProcess = nullptr;
    }
}

void abandonChild(StdoutPipe& pipe, PROCESS_INFORMATION& info)
{
    if (pipe.read != nullptr)
    {
        CloseHandle(pipe.read);
        pipe.read = nullptr;
    }
    closeProcessHandles(info);
}

bool waitForHiddenChild(
    PROCESS_INFORMATION& info,
    DWORD timeoutMs,
    CompanionHiddenChildResult& resultOut)
{
    const DWORD wait = WaitForSingleObject(info.hProcess, timeoutMs);
    if (wait == WAIT_OBJECT_0)
    {
        return true;
    }
    if (wait == WAIT_TIMEOUT)
    {
        resultOut.timedOut = true;
        TerminateProcess(info.hProcess, 1);
        if (WaitForSingleObject(info.hProcess, 2000) == WAIT_OBJECT_0)
        {
            return true;
        }
        resultOut.error = "child still running after terminate";
        return false;
    }
    resultOut.error = "WaitForSingleObject failed";
    TerminateProcess(info.hProcess, 1);
    WaitForSingleObject(info.hProcess, 2000);
    return false;
}
} // namespace

bool runHiddenChild(const CompanionHiddenChild& child, CompanionHiddenChildResult& resultOut)
{
    resultOut = CompanionHiddenChildResult{};
    StdoutPipe pipe;
    if (!createStdoutPipe(pipe, resultOut.error))
    {
        return false;
    }
    PROCESS_INFORMATION info = {};
    if (!spawnHiddenProcess(child, pipe.write, info, resultOut.error))
    {
        return false;
    }
    resultOut.spawned = true;
    CloseHandle(pipe.write);
    pipe.write = nullptr;
    if (!waitForHiddenChild(info, child.timeoutMs, resultOut))
    {
        abandonChild(pipe, info);
        return false;
    }
    if (pipe.read != nullptr)
    {
        resultOut.stdoutText = drainPipe(pipe.read);
    }
    GetExitCodeProcess(info.hProcess, &resultOut.exitCode);
    closeProcessHandles(info);
    return true;
}
