#include "CompanionDialogState.h"

#include "CompanionDialog.h"

#include "CompanionCopy.h"
#include "CompanionWinUtil.h"

#include <string>
#include <vector>

namespace
{
const COLORREF kPanelFill = RGB(230, 230, 230);

struct LayoutMetrics
{
    UINT dpi = 96;
    int margin = 0;
    int buttonWidth = 0;
    int buttonHeight = 0;
    int buttonGap = 0;
    int checkboxWidth = 0;
    int panelPad = 0;
    int lineGap = 0;
    int innerWidth = 0;
    int clientBottom = 0;
};

struct CompanionControlSpec
{
    HWND parent = nullptr;
    int id = 0;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    const wchar_t* title = nullptr;
    HINSTANCE instance = nullptr;
    HFONT font = nullptr;
    DWORD style = 0;
};

int scalePx(int value, UINT dpi)
{
    return MulDiv(value, static_cast<int>(dpi), 96);
}

void applyUiFont(HWND hwnd, HFONT font)
{
    if (font == nullptr)
    {
        return;
    }
    SendMessageW(hwnd, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
}

HFONT createUiFont(HWND hwnd)
{
    const UINT dpi = GetDpiForWindow(hwnd);
    LOGFONTW logFont = {};
    logFont.lfHeight = -MulDiv(9, static_cast<int>(dpi), 72);
    logFont.lfWeight = FW_NORMAL;
    logFont.lfQuality = CLEARTYPE_QUALITY;
    wcscpy_s(logFont.lfFaceName, L"Segoe UI");
    return CreateFontIndirectW(&logFont);
}

HWND createChild(const CompanionControlSpec& spec, const wchar_t* className)
{
    HWND hwnd = CreateWindowExW(
        0,
        className,
        spec.title,
        spec.style,
        spec.x,
        spec.y,
        spec.width,
        spec.height,
        spec.parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(spec.id)),
        spec.instance,
        nullptr);
    applyUiFont(hwnd, spec.font);
    return hwnd;
}

LayoutMetrics measureLayout(HWND hwnd)
{
    LayoutMetrics metrics;
    metrics.dpi = GetDpiForWindow(hwnd);
    RECT client = {};
    GetClientRect(hwnd, &client);
    metrics.margin = scalePx(kCompanionMargin, metrics.dpi);
    metrics.buttonHeight = scalePx(kCompanionButtonHeight, metrics.dpi);
    metrics.buttonGap = scalePx(kCompanionButtonGap, metrics.dpi);
    metrics.panelPad = scalePx(kCompanionPanelPad, metrics.dpi);
    metrics.lineGap = scalePx(kCompanionLineGap, metrics.dpi);
    metrics.innerWidth = (client.right - client.left) - metrics.margin * 2;
    metrics.clientBottom = client.bottom - client.top;
    return metrics;
}

void addActionButtons(HWND hwnd, CompanionDialogState& state, HINSTANCE instance, const LayoutMetrics& metrics)
{
    CompanionControlSpec spec;
    spec.parent = hwnd;
    spec.instance = instance;
    spec.font = state.uiFont;
    spec.style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    spec.y = metrics.margin;
    spec.width = metrics.buttonWidth;
    spec.height = metrics.buttonHeight;
    spec.id = kIdRepair;
    spec.x = metrics.margin;
    spec.title = L"Repair Windows MIDI Service";
    state.repair = createChild(spec, L"BUTTON");
    spec.id = kIdRestart;
    spec.x = metrics.margin + metrics.buttonWidth + metrics.buttonGap;
    spec.title = L"Restart Bridge Session";
    state.restart = createChild(spec, L"BUTTON");
}

void addInfoPanels(HWND hwnd, CompanionDialogState& state, HINSTANCE instance, const LayoutMetrics& metrics)
{
    const int panelY = metrics.margin + metrics.buttonHeight + metrics.buttonGap;
    CompanionControlSpec spec;
    spec.parent = hwnd;
    spec.instance = instance;
    spec.font = state.uiFont;
    spec.style = WS_CHILD | WS_VISIBLE | SS_OWNERDRAW;
    spec.x = metrics.margin;
    spec.width = metrics.innerWidth;
    spec.height = scalePx(kCompanionFactLineHeight, metrics.dpi) + metrics.panelPad * 2;
    spec.title = L"";
    spec.id = kIdFacts;
    spec.y = panelY;
    state.facts = createChild(spec, L"STATIC");
    spec.id = kIdNote;
    spec.y = panelY + spec.height + metrics.buttonGap;
    state.note = createChild(spec, L"STATIC");
}

int measureStartWithWindowsWidth(HWND hwnd, HFONT font, UINT dpi)
{
    const std::wstring title = utf8ToWide(kCompanionStartWithWindowsLabel);
    HDC hdc = GetDC(hwnd);
    const HGDIOBJ previous = SelectObject(hdc, font);
    SIZE size = {};
    GetTextExtentPoint32W(hdc, title.c_str(), static_cast<int>(title.size()), &size);
    SelectObject(hdc, previous);
    ReleaseDC(hwnd, hdc);
    return size.cx + scalePx(16, dpi) + scalePx(8, dpi);
}

void applyTopRowWidths(HWND hwnd, LayoutMetrics& metrics, HFONT font)
{
    metrics.checkboxWidth = measureStartWithWindowsWidth(hwnd, font, metrics.dpi);
    const int leftoverRaw = metrics.innerWidth - metrics.buttonGap * 2 - metrics.checkboxWidth;
    const int leftover = leftoverRaw < 2 ? 2 : leftoverRaw;
    metrics.buttonWidth = leftover / 2;
}

void addLogonCheckbox(HWND hwnd, CompanionDialogState& state, HINSTANCE instance, const LayoutMetrics& metrics)
{
    const std::wstring title = utf8ToWide(kCompanionStartWithWindowsLabel);
    CompanionControlSpec spec;
    spec.parent = hwnd;
    spec.instance = instance;
    spec.font = state.uiFont;
    spec.style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX;
    spec.x = metrics.margin + metrics.buttonWidth + metrics.buttonGap + metrics.buttonWidth
        + metrics.buttonGap;
    spec.y = metrics.margin;
    spec.width = metrics.checkboxWidth;
    spec.height = metrics.buttonHeight;
    spec.id = kIdStartWithWindows;
    spec.title = title.c_str();
    state.startWithWindows = createChild(spec, L"BUTTON");
}

struct TextWalkSpec
{
    HDC hdc = nullptr;
    const CompanionDialogState* state = nullptr;
    RECT bounds = {};
    const std::wstring* text = nullptr;
    bool paint = false;
};

void splitFactLines(const std::wstring& block, std::vector<std::wstring>& lines)
{
    if (block.empty())
    {
        return;
    }
    std::size_t start = 0;
    while (start <= block.size())
    {
        const std::size_t end = block.find(L"\r\n", start);
        if (end == std::wstring::npos)
        {
            lines.push_back(block.substr(start));
            return;
        }
        lines.push_back(block.substr(start, end - start));
        start = end + 2;
    }
}

std::wstring combinedFactsText(const CompanionDialogState& state)
{
    if (state.factsBody.empty())
    {
        return state.activity;
    }
    if (state.activity.empty())
    {
        return state.factsBody;
    }
    return state.factsBody + L"\r\n" + state.activity;
}

int walkTextLines(const TextWalkSpec& spec)
{
    if (spec.text == nullptr || spec.state == nullptr)
    {
        return 0;
    }
    std::vector<std::wstring> lines;
    splitFactLines(*spec.text, lines);
    int y = spec.bounds.top;
    for (std::size_t index = 0; index < lines.size(); ++index)
    {
        RECT lineRc = {spec.bounds.left, y, spec.bounds.right, spec.bounds.bottom};
        DrawTextW(
            spec.hdc, lines[index].c_str(), -1, &lineRc, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        if (spec.paint)
        {
            lineRc.right = spec.bounds.right;
            DrawTextW(
                spec.hdc, lines[index].c_str(), -1, &lineRc, DT_WORDBREAK | DT_NOPREFIX);
        }
        y = lineRc.bottom;
        if (index + 1 < lines.size())
        {
            y += spec.state->lineGapPx;
        }
    }
    return y - spec.bounds.top;
}

int measureTextHeight(HDC hdc, const CompanionDialogState& state, int textWidth, const std::wstring& text)
{
    TextWalkSpec spec;
    spec.hdc = hdc;
    spec.state = &state;
    spec.bounds = {0, 0, textWidth, 4096};
    spec.text = &text;
    spec.paint = false;
    return walkTextLines(spec);
}
} // namespace

COLORREF companionPanelColor()
{
    return kPanelFill;
}

void layoutCompanionControls(HWND hwnd, CompanionDialogState& state, HINSTANCE instance)
{
    LayoutMetrics metrics = measureLayout(hwnd);
    state.uiFont = createUiFont(hwnd);
    state.panelBrush = CreateSolidBrush(kPanelFill);
    state.panelPadPx = metrics.panelPad;
    state.lineGapPx = metrics.lineGap;
    state.marginPx = metrics.margin;
    state.buttonHeightPx = metrics.buttonHeight;
    state.buttonGapPx = metrics.buttonGap;
    applyTopRowWidths(hwnd, metrics, state.uiFont);
    addActionButtons(hwnd, state, instance, metrics);
    addInfoPanels(hwnd, state, instance, metrics);
    addLogonCheckbox(hwnd, state, instance, metrics);
}

void destroyCompanionDialogChrome(CompanionDialogState& state)
{
    if (state.uiFont != nullptr)
    {
        DeleteObject(state.uiFont);
        state.uiFont = nullptr;
    }
    if (state.panelBrush != nullptr)
    {
        DeleteObject(state.panelBrush);
        state.panelBrush = nullptr;
    }
}

void movePanel(HWND hwnd, const RECT& box)
{
    SetWindowPos(
        hwnd,
        nullptr,
        box.left,
        box.top,
        box.right - box.left,
        box.bottom - box.top,
        SWP_NOZORDER | SWP_NOACTIVATE);
}

int paddedHeight(const CompanionDialogState& state, int textHeight)
{
    return state.panelPadPx + textHeight + state.panelPadPx;
}

struct CompanionContentBoxes
{
    RECT facts = {};
    RECT note = {};
    int clientHeight = 0;
};

CompanionContentBoxes measureCompanionContent(
    const CompanionDialogState& state,
    int innerWidth,
    int factsText,
    int noteText)
{
    CompanionContentBoxes boxes;
    const int factsHeight = paddedHeight(state, factsText);
    const int noteHeight = paddedHeight(state, noteText);
    const int panelY = state.marginPx + state.buttonHeightPx + state.buttonGapPx;
    const int noteY = panelY + factsHeight + state.buttonGapPx;
    const int right = state.marginPx + innerWidth;
    boxes.facts = {state.marginPx, panelY, right, panelY + factsHeight};
    boxes.note = {state.marginPx, noteY, right, noteY + noteHeight};
    boxes.clientHeight = noteY + noteHeight + state.marginPx;
    return boxes;
}

void applyCompanionContentBoxes(CompanionDialogState& state, const CompanionContentBoxes& boxes)
{
    movePanel(state.facts, boxes.facts);
    movePanel(state.note, boxes.note);
}

void sizeCompanionToContent(HWND hwnd, CompanionDialogState& state)
{
    RECT client = {};
    GetClientRect(hwnd, &client);
    const int innerWidth = client.right - client.left - state.marginPx * 2;
    const int textWidth = innerWidth - state.panelPadPx * 2;
    const std::wstring facts = combinedFactsText(state);
    HDC hdc = GetDC(hwnd);
    const HGDIOBJ previous = SelectObject(hdc, state.uiFont);
    const int factsText = measureTextHeight(hdc, state, textWidth, facts);
    const int noteText = measureTextHeight(hdc, state, textWidth, state.noteBody);
    SelectObject(hdc, previous);
    ReleaseDC(hwnd, hdc);
    const CompanionContentBoxes boxes =
        measureCompanionContent(state, innerWidth, factsText, noteText);
    applyCompanionContentBoxes(state, boxes);
    RECT outer = {0, 0, client.right - client.left, boxes.clientHeight};
    const DWORD style = static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_STYLE));
    const DWORD exStyle = static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_EXSTYLE));
    AdjustWindowRectEx(&outer, style, FALSE, exStyle);
    SetWindowPos(
        hwnd,
        nullptr,
        0,
        0,
        outer.right - outer.left,
        outer.bottom - outer.top,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void drawGrayTextPanel(const DRAWITEMSTRUCT& item, const CompanionDialogState& state, const std::wstring& text)
{
    FillRect(item.hDC, &item.rcItem, state.panelBrush);
    if (state.uiFont == nullptr)
    {
        return;
    }
    const HGDIOBJ previous = SelectObject(item.hDC, state.uiFont);
    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, RGB(32, 32, 32));
    TextWalkSpec spec;
    spec.hdc = item.hDC;
    spec.state = &state;
    spec.bounds = item.rcItem;
    spec.bounds.left += state.panelPadPx;
    spec.bounds.top += state.panelPadPx;
    spec.bounds.right -= state.panelPadPx;
    spec.bounds.bottom -= state.panelPadPx;
    spec.text = &text;
    spec.paint = true;
    walkTextLines(spec);
    SelectObject(item.hDC, previous);
}

void drawCompanionFactsPanel(const CompanionDialogState& state, const DRAWITEMSTRUCT& item)
{
    if (state.panelBrush == nullptr)
    {
        return;
    }
    if (item.hwndItem == state.facts)
    {
        const std::wstring text = combinedFactsText(state);
        drawGrayTextPanel(item, state, text);
        return;
    }
    if (item.hwndItem == state.note)
    {
        drawGrayTextPanel(item, state, state.noteBody);
    }
}
