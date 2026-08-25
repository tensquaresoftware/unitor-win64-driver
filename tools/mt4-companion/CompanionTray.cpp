#include "CompanionTray.h"

#include "CompanionDialog.h"
#include "CompanionDialogState.h"
#include "CompanionRecovery.h"
#include "CompanionWinUtil.h"

#include <shellapi.h>

namespace
{
const UINT kTrayIconId = 1;

NOTIFYICONDATAW makeTrayData(HWND hwnd)
{
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = hwnd;
    data.uID = kTrayIconId;
    return data;
}
} // namespace

bool restoreCompanionTrayIcon(HWND hwnd)
{
    removeCompanionTrayIcon(hwnd);
    return addCompanionTrayIcon(hwnd);
}

bool addCompanionTrayIcon(HWND hwnd)
{
    NOTIFYICONDATAW data = makeTrayData(hwnd);
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    data.uCallbackMessage = kMsgTrayIcon;
    data.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    const std::wstring tip = utf8ToWide(kCompanionProductName);
    wcsncpy_s(data.szTip, tip.c_str(), _TRUNCATE);
    if (Shell_NotifyIconW(NIM_ADD, &data) == 0)
    {
        return false;
    }
    data.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &data);
    return true;
}

void removeCompanionTrayIcon(HWND hwnd)
{
    NOTIFYICONDATAW data = makeTrayData(hwnd);
    Shell_NotifyIconW(NIM_DELETE, &data);
}

void showCompanionWindowCentered(HWND hwnd)
{
    if (IsIconic(hwnd) != 0)
    {
        ShowWindow(hwnd, SW_RESTORE);
    }
    RECT windowRect = {};
    GetWindowRect(hwnd, &windowRect);
    const int width = windowRect.right - windowRect.left;
    const int height = windowRect.bottom - windowRect.top;
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    const HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (GetMonitorInfoW(monitor, &info) == 0)
    {
        ShowWindow(hwnd, SW_SHOW);
        SetForegroundWindow(hwnd);
        return;
    }
    const RECT& work = info.rcWork;
    const int x = work.left + (work.right - work.left - width) / 2;
    const int y = work.top + (work.bottom - work.top - height) / 2;
    SetWindowPos(
        hwnd,
        HWND_TOP,
        x,
        y,
        0,
        0,
        SWP_NOSIZE | SWP_SHOWWINDOW);
    SetForegroundWindow(hwnd);
}

void showExistingCompanionWindow()
{
    HWND hwnd = FindWindowW(kCompanionWindowClass, nullptr);
    if (hwnd == nullptr)
    {
        return;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (processId != 0)
    {
        AllowSetForegroundWindow(processId);
    }
    PostMessageW(hwnd, kMsgShowFromOtherInstance, 0, 0);
}

void showCompanionTrayMenu(HWND hwnd)
{
    POINT cursor = {};
    GetCursorPos(&cursor);
    HMENU menu = CreatePopupMenu();
    if (menu == nullptr)
    {
        return;
    }
    AppendMenuW(menu, MF_STRING, kIdTrayOpen, L"Open");
    AppendMenuW(menu, MF_STRING, kIdTrayExit, L"Exit");
    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_RIGHTBUTTON, cursor.x, cursor.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
}

void handleCompanionTrayNotify(HWND hwnd, LPARAM lParam)
{
    const UINT notify = LOWORD(lParam);
    if (notify == NIN_SELECT || notify == NIN_KEYSELECT || notify == WM_LBUTTONUP)
    {
        showCompanionWindowCentered(hwnd);
        return;
    }
    if (notify == WM_CONTEXTMENU || notify == WM_RBUTTONUP)
    {
        showCompanionTrayMenu(hwnd);
    }
}
