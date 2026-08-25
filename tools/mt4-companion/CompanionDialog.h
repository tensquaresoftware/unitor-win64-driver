#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

inline constexpr wchar_t kCompanionWindowClass[] = L"UnitorMt4CompanionWindow";
inline constexpr int kCompanionWindowWidth = 460;
inline constexpr int kCompanionWindowHeight = 300;

LRESULT CALLBACK companionWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
int runCompanionWindow(HINSTANCE instance, int showCmd);
