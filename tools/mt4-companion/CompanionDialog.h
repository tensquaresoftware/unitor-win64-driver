#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

inline constexpr wchar_t kCompanionWindowClass[] = L"UnitorMt4CompanionWindow";
inline constexpr wchar_t kCompanionOwnerClass[] = L"UnitorMt4CompanionOwner";
inline constexpr wchar_t kCompanionMutexName[] = L"Local\\UnitorMt4Companion";
inline constexpr int kCompanionMargin = 16;
inline constexpr int kCompanionButtonWidth = 250;
inline constexpr int kCompanionButtonGap = 12;
inline constexpr int kCompanionButtonHeight = 28;
inline constexpr int kCompanionPanelPad = 5;
inline constexpr int kCompanionLineGap = 5;
inline constexpr int kCompanionFactLineHeight = 18;
inline constexpr int kCompanionFactLines = 2;
inline constexpr int kCompanionWindowWidth = kCompanionMargin + kCompanionButtonWidth
    + kCompanionButtonGap + kCompanionButtonWidth + kCompanionMargin;
inline constexpr int kCompanionWindowHeight = kCompanionMargin + kCompanionButtonHeight
    + kCompanionButtonGap + kCompanionPanelPad
    + kCompanionFactLineHeight * kCompanionFactLines
    + kCompanionLineGap * (kCompanionFactLines - 1)
    + kCompanionPanelPad + kCompanionMargin;

LRESULT CALLBACK companionWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
int runCompanionWindow(HINSTANCE instance, int showCmd);
