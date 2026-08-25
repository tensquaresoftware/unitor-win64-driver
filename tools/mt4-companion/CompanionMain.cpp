#include "CompanionDialog.h"
#include "CompanionMidiEnum.h"
#include "CompanionMidisrv.h"
#include "CompanionRecovery.h"
#include "CompanionWinUtil.h"

#include <commctrl.h>

namespace
{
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
} // namespace

int runCompanionWindow(HINSTANCE instance, int showCmd)
{
    INITCOMMONCONTROLSEX controls = {};
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&controls);
    if (!registerCompanionWindowClass(instance))
    {
        return 1;
    }
    const std::wstring title = utf8ToWide(kCompanionProductName);
    HWND hwnd = CreateWindowExW(
        0,
        kCompanionWindowClass,
        title.c_str(),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        kCompanionWindowWidth,
        kCompanionWindowHeight,
        nullptr,
        nullptr,
        instance,
        nullptr);
    if (hwnd == nullptr)
    {
        return 1;
    }
    ShowWindow(hwnd, showCmd);
    UpdateWindow(hwnd);
    MSG message = {};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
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
    return runCompanionWindow(instance, showCmd);
}
