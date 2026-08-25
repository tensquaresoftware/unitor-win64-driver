#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

bool restoreCompanionTrayIcon(HWND hwnd);
bool addCompanionTrayIcon(HWND hwnd);
void removeCompanionTrayIcon(HWND hwnd);
void showCompanionWindowCentered(HWND hwnd);
void showCompanionTrayMenu(HWND hwnd);
void handleCompanionTrayNotify(HWND hwnd, LPARAM lParam);
void showExistingCompanionWindow();
