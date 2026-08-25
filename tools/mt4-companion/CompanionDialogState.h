#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <string>

#include "CompanionRecovery.h"
#include "CompanionStatus.h"

inline constexpr int kIdFacts = 101;
inline constexpr int kIdNote = 106;
inline constexpr int kIdRestart = 201;
inline constexpr int kIdRepair = 202;
inline constexpr int kIdStartWithWindows = 203;
inline constexpr int kIdTrayOpen = 401;
inline constexpr int kIdTrayExit = 402;
inline constexpr UINT kMsgTrayIcon = WM_APP + 40;
inline constexpr UINT kMsgShowFromOtherInstance = WM_APP + 41;

struct CompanionDialogState
{
    HWND facts = nullptr;
    HWND note = nullptr;
    HWND restart = nullptr;
    HWND repair = nullptr;
    HWND startWithWindows = nullptr;
    HBRUSH panelBrush = nullptr;
    HFONT uiFont = nullptr;
    std::wstring factsBody;
    std::wstring activity;
    std::wstring noteBody;
    CompanionStatusFacts lastFacts;
    CompanionUsbFact lastUsb;
    int panelPadPx = 5;
    int lineGapPx = 5;
    int marginPx = 16;
    int buttonHeightPx = 28;
    int buttonGapPx = 12;
    bool busy = false;
    bool trayAdded = false;
    bool logonSyncFailed = false;
    std::string preservedActivityUtf8;
};

void layoutCompanionControls(HWND hwnd, CompanionDialogState& state, HINSTANCE instance);
void destroyCompanionDialogChrome(CompanionDialogState& state);
void sizeCompanionToContent(HWND hwnd, CompanionDialogState& state);
void drawCompanionFactsPanel(const CompanionDialogState& state, const DRAWITEMSTRUCT& item);
void invalidateCompanionFacts(CompanionDialogState& state);
LRESULT colorCompanionControls(CompanionDialogState& state, WPARAM wParam, LPARAM lParam);
COLORREF companionPanelColor();
