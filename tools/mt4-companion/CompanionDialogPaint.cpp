#include "CompanionDialogState.h"

void invalidateCompanionFacts(CompanionDialogState& state)
{
    if (state.facts == nullptr || state.uiFont == nullptr)
    {
        return;
    }
    HWND hwnd = GetParent(state.facts);
    if (hwnd != nullptr)
    {
        sizeCompanionToContent(hwnd, state);
    }
    InvalidateRect(state.facts, nullptr, TRUE);
    if (state.note != nullptr)
    {
        InvalidateRect(state.note, nullptr, TRUE);
    }
}

LRESULT colorCompanionControls(CompanionDialogState& state, WPARAM wParam, LPARAM lParam)
{
    const HWND control = reinterpret_cast<HWND>(lParam);
    const HDC hdc = reinterpret_cast<HDC>(wParam);
    if (control == state.startWithWindows)
    {
        SetBkColor(hdc, GetSysColor(COLOR_WINDOW));
        SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));
        return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
    }
    if (control != state.facts || state.panelBrush == nullptr)
    {
        return 0;
    }
    SetBkColor(hdc, companionPanelColor());
    SetTextColor(hdc, RGB(32, 32, 32));
    return reinterpret_cast<LRESULT>(state.panelBrush);
}
