#include "CompanionDialog.h"
#include "CompanionLogon.h"
#include "CompanionMidiEnum.h"
#include "CompanionMidisrv.h"
#include "CompanionRecovery.h"
#include "CompanionTray.h"
#include "CompanionWinUtil.h"

#include <commctrl.h>

namespace
{
const DWORD kCompanionWindowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;

bool registerCompanionWindowClass(HINSTANCE instance)
{
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = companionWndProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = kCompanionWindowClass;
    return RegisterClassExW(&windowClass) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

bool registerOwnerWindowClass(HINSTANCE instance)
{
    WNDCLASSEXW windowClass = {};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = DefWindowProcW;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kCompanionOwnerClass;
    return RegisterClassExW(&windowClass) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

SIZE companionOuterPixelSize()
{
    const UINT dpi = GetDpiForSystem();
    RECT outer = {
        0,
        0,
        MulDiv(kCompanionWindowWidth, static_cast<int>(dpi), 96),
        MulDiv(kCompanionWindowHeight, static_cast<int>(dpi), 96)};
    AdjustWindowRectEx(&outer, kCompanionWindowStyle, FALSE, 0);
    SIZE size = {};
    size.cx = outer.right - outer.left;
    size.cy = outer.bottom - outer.top;
    return size;
}

HWND createHiddenOwner(HINSTANCE instance)
{
    return CreateWindowExW(
        WS_EX_TOOLWINDOW,
        kCompanionOwnerClass,
        L"",
        WS_POPUP,
        0,
        0,
        0,
        0,
        nullptr,
        nullptr,
        instance,
        nullptr);
}
int pumpCompanionMessages(HWND hwnd)
{
    MSG message = {};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        if (IsDialogMessageW(hwnd, &message) == 0)
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    return static_cast<int>(message.wParam);
}

HWND createCompanionWindow(HINSTANCE instance, HWND owner)
{
    const std::wstring title = utf8ToWide(kCompanionProductName);
    const SIZE outer = companionOuterPixelSize();
    return CreateWindowExW(
        0,
        kCompanionWindowClass,
        title.c_str(),
        kCompanionWindowStyle,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        outer.cx,
        outer.cy,
        owner,
        nullptr,
        instance,
        nullptr);
}

enum class CompanionMutexClaim
{
    Owned,
    AlreadyRunning,
    Failed
};

HANDLE gCompanionGuiMutex = nullptr;

void releaseCompanionGuiMutex()
{
    if (gCompanionGuiMutex == nullptr)
    {
        return;
    }
    CloseHandle(gCompanionGuiMutex);
    gCompanionGuiMutex = nullptr;
}

CompanionMutexClaim claimCompanionGuiMutex()
{
    gCompanionGuiMutex = CreateMutexW(nullptr, TRUE, kCompanionMutexName);
    if (gCompanionGuiMutex == nullptr)
    {
        return CompanionMutexClaim::Failed;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        releaseCompanionGuiMutex();
        return CompanionMutexClaim::AlreadyRunning;
    }
    return CompanionMutexClaim::Owned;
}

int runCompanionGuiOrForward(HINSTANCE instance, int showCmd)
{
    const bool tray = commandHasFlag(GetCommandLineW(), kCompanionTrayFlag);
    const CompanionMutexClaim claim = claimCompanionGuiMutex();
    if (claim == CompanionMutexClaim::Failed)
    {
        return 1;
    }
    if (claim == CompanionMutexClaim::AlreadyRunning)
    {
        if (companionShouldForwardShow(tray))
        {
            showExistingCompanionWindow();
        }
        return 0;
    }
    const int code = runCompanionWindow(instance, companionGuiShowCommand(showCmd, tray));
    releaseCompanionGuiMutex();
    return code;
}
} // namespace

int runCompanionWindow(HINSTANCE instance, int showCmd)
{
    INITCOMMONCONTROLSEX controls = {};
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&controls);
    if (!registerCompanionWindowClass(instance) || !registerOwnerWindowClass(instance))
    {
        return 1;
    }
    HWND owner = createHiddenOwner(instance);
    if (owner == nullptr)
    {
        return 1;
    }
    HWND hwnd = createCompanionWindow(instance, owner);
    if (hwnd == nullptr)
    {
        DestroyWindow(owner);
        return 1;
    }
    ShowWindow(hwnd, showCmd);
    UpdateWindow(hwnd);
    return pumpCompanionMessages(hwnd);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR /*cmdLine*/, int showCmd)
{
    const wchar_t* command = GetCommandLineW();
    if (commandHasFlag(command, kCompanionRepairFlag))
    {
        return runElevatedMidisrvReset();
    }
    if (commandHasFlag(command, kCompanionEnumFlag))
    {
        return runEnumMidiNamesCommand();
    }
    if (commandHasFlag(command, kCompanionRegisterLogonFlag))
    {
        return runCompanionLogonRegisterCommand();
    }
    if (commandHasFlag(command, kCompanionUnregisterLogonFlag))
    {
        return runCompanionLogonUnregisterCommand();
    }
    return runCompanionGuiOrForward(instance, showCmd);
}
