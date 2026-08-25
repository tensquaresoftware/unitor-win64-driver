#include "CompanionWinUtil.h"

#include <shellapi.h>

#include "CompanionRecovery.h"

std::string wideToUtf8(const std::wstring& wide)
{
    if (wide.empty())
    {
        return {};
    }
    const int needed = WideCharToMultiByte(
        CP_UTF8, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (needed <= 1)
    {
        return {};
    }
    std::string utf8(static_cast<std::size_t>(needed - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, utf8.data(), needed, nullptr, nullptr);
    return utf8;
}

std::wstring utf8ToWide(const std::string& utf8)
{
    if (utf8.empty())
    {
        return {};
    }
    const int needed = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    if (needed <= 1)
    {
        return {};
    }
    std::wstring wide(static_cast<std::size_t>(needed - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, wide.data(), needed);
    return wide;
}

bool commandHasFlag(const wchar_t* commandLine, const wchar_t* flag)
{
    if (commandLine == nullptr || flag == nullptr)
    {
        return false;
    }
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(commandLine, &argc);
    if (argv == nullptr)
    {
        return false;
    }
    bool found = false;
    for (int index = 0; index < argc; ++index)
    {
        if (lstrcmpiW(argv[index], flag) == 0)
        {
            found = true;
            break;
        }
    }
    LocalFree(argv);
    return found;
}

void joinDirectoryFile(
    const std::wstring& directory,
    const wchar_t* file,
    std::wstring& pathOut)
{
    pathOut = directory;
    if (!pathOut.empty())
    {
        const wchar_t last = pathOut.back();
        if (last != L'\\' && last != L'/')
        {
            pathOut += L'\\';
        }
    }
    pathOut += file;
}

bool resolveSelfExecutablePath(std::wstring& pathOut, std::string& errorOut)
{
    std::wstring buffer(MAX_PATH, L'\0');
    for (;;)
    {
        const DWORD capacity = static_cast<DWORD>(buffer.size());
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), capacity);
        if (length == 0)
        {
            errorOut = "GetModuleFileNameW failed for companion path";
            return false;
        }
        if (length < capacity)
        {
            buffer.resize(length);
            pathOut = std::move(buffer);
            return true;
        }
        buffer.assign(buffer.size() * 2, L'\0');
    }
}

bool resolveSelfDirectory(std::wstring& directoryOut, std::string& errorOut)
{
    std::wstring self;
    if (!resolveSelfExecutablePath(self, errorOut))
    {
        return false;
    }
    const std::size_t slash = self.find_last_of(L"\\/");
    if (slash == std::wstring::npos)
    {
        errorOut = "Companion path has no directory";
        return false;
    }
    directoryOut = self.substr(0, slash);
    return true;
}

bool resolveSiblingBridgePath(std::wstring& pathOut, std::string& errorOut)
{
    std::wstring directory;
    if (!resolveSelfDirectory(directory, errorOut))
    {
        return false;
    }
    joinDirectoryFile(directory, kCompanionBridgeExeName, pathOut);
    if (GetFileAttributesW(pathOut.c_str()) == INVALID_FILE_ATTRIBUTES)
    {
        errorOut = "Bridge.exe was not found next to Unitor MT4 Companion";
        return false;
    }
    return true;
}

bool pathsEqualIgnoreCase(const std::wstring& left, const std::wstring& right)
{
    return CompareStringOrdinal(left.c_str(), -1, right.c_str(), -1, TRUE) == CSTR_EQUAL;
}
