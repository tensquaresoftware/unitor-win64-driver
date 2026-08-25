#include "CompanionDialog.h"

#include "CompanionCopy.h"
#include "CompanionDialogState.h"
#include "CompanionLogon.h"
#include "CompanionRecovery.h"
#include "CompanionSnapshot.h"
#include "CompanionTray.h"
#include "CompanionWin32Host.h"
#include "CompanionWinUtil.h"

#include <shellapi.h>
#include <string>
#include <thread>

namespace
{
const UINT kMsgSnapshotReady = WM_APP + 1;
const UINT kMsgActionDone = WM_APP + 2;
const UINT kMsgClearBusy = WM_APP + 3;

struct CompanionActionNotice
{
    std::wstring status;
    bool success = false;
};

void paintFacts(CompanionDialogState& state)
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

void setActivity(CompanionDialogState& state, const char* detail)
{
    state.activity = utf8ToWide(formatCompanionActivity(detail));
    state.noteBody = utf8ToWide(formatCompanionNote(state.lastFacts, state.lastUsb, detail));
    paintFacts(state);
}

void applyFactsToUi(CompanionDialogState& state, const CompanionLiveSnapshot& live)
{
    state.lastFacts = live.facts;
    state.lastUsb = live.usb;
    state.factsBody = utf8ToWide(formatCompanionFactsBlock(live.facts, live.probe, live.usb));
    EnableWindow(state.restart, companionRestartEnabled(live.facts) ? TRUE : FALSE);
    EnableWindow(state.repair, companionRepairEnabled(live.facts) ? TRUE : FALSE);
    setActivity(state, kCompanionActivityReady);
}

void setBusy(CompanionDialogState& state, bool busy, const char* detail)
{
    state.busy = busy;
    EnableWindow(state.restart, busy ? FALSE : TRUE);
    EnableWindow(state.repair, busy ? FALSE : TRUE);
    setActivity(state, detail);
}

void postSnapshot(HWND hwnd, const CompanionLiveSnapshot& live)
{
    auto* heap = new CompanionLiveSnapshot(live);
    if (PostMessageW(hwnd, kMsgSnapshotReady, 0, reinterpret_cast<LPARAM>(heap)) == 0)
    {
        delete heap;
        PostMessageW(hwnd, kMsgClearBusy, 0, 0);
    }
}

void postActionNotice(HWND hwnd, const std::string& utf8, bool success)
{
    auto* heap = new CompanionActionNotice;
    heap->status = utf8ToWide(utf8);
    heap->success = success;
    if (PostMessageW(hwnd, kMsgActionDone, 0, reinterpret_cast<LPARAM>(heap)) == 0)
    {
        delete heap;
        PostMessageW(hwnd, kMsgClearBusy, 0, 0);
    }
}

void startRefresh(HWND hwnd, CompanionDialogState& state)
{
    if (state.busy)
    {
        return;
    }
    setBusy(state, true, kCompanionActivityChecking);
    std::thread([hwnd]() {
        postSnapshot(hwnd, collectCompanionLiveSnapshot());
    }).detach();
}

void startRestart(HWND hwnd, CompanionDialogState& state)
{
    if (state.busy)
    {
        return;
    }
    setBusy(state, true, kCompanionActivityRestarting);
    std::thread([hwnd]() {
        Win32CompanionSessionHost host;
        std::string error;
        const bool ok = restartBridgeOnce(host, error);
        postActionNotice(hwnd, companionPostedActionText(ok, error, kRestartSuccessMessage), ok);
    }).detach();
}

void startRepair(HWND hwnd, CompanionDialogState& state)
{
    if (state.busy)
    {
        return;
    }
    setBusy(state, true, kCompanionActivityRepairing);
    std::thread([hwnd]() {
        Win32CompanionMidiRepair repair;
        std::string error;
        const CompanionRepairOutcome outcome = repairWindowsMidiOnce(repair, error);
        const bool ok = outcome == CompanionRepairOutcome::Succeeded;
        postActionNotice(hwnd, companionPostedActionText(ok, error, kRepairSuccessMessage), ok);
    }).detach();
}

void syncLogonCheckbox(CompanionDialogState& state)
{
    if (state.startWithWindows == nullptr)
    {
        return;
    }
    const WPARAM check = companionLogonIsEnabled() ? BST_CHECKED : BST_UNCHECKED;
    SendMessageW(state.startWithWindows, BM_SETCHECK, check, 0);
}

void onStartWithWindowsClicked(CompanionDialogState& state)
{
    if (state.startWithWindows == nullptr)
    {
        return;
    }
    const bool wanted =
        SendMessageW(state.startWithWindows, BM_GETCHECK, 0, 0) == BST_CHECKED;
    std::string error;
    if (applyCompanionLogonWanted(wanted, error))
    {
        return;
    }
    const WPARAM revert = wanted ? BST_UNCHECKED : BST_CHECKED;
    SendMessageW(state.startWithWindows, BM_SETCHECK, revert, 0);
    setActivity(state, kCompanionActivityLogonFailed);
}

void onCommand(HWND hwnd, CompanionDialogState& state, int id)
{
    if (id == kIdRestart)
    {
        startRestart(hwnd, state);
        return;
    }
    if (id == kIdRepair)
    {
        startRepair(hwnd, state);
        return;
    }
    if (id == kIdStartWithWindows)
    {
        onStartWithWindowsClicked(state);
        return;
    }
    if (id == kIdTrayOpen)
    {
        showCompanionWindowCentered(hwnd);
        return;
    }
    if (id == kIdTrayExit)
    {
        DestroyWindow(hwnd);
    }
}

void leaveBusy(CompanionDialogState& state)
{
    state.busy = false;
    EnableWindow(state.restart, TRUE);
    EnableWindow(state.repair, TRUE);
}

void onSnapshotReady(HWND hwnd, CompanionDialogState& state, LPARAM lParam)
{
    auto* live = reinterpret_cast<CompanionLiveSnapshot*>(lParam);
    state.busy = false;
    applyFactsToUi(state, *live);
    delete live;
    (void)hwnd;
}

void onActionDone(HWND hwnd, CompanionDialogState& state, LPARAM lParam)
{
    auto* notice = reinterpret_cast<CompanionActionNotice*>(lParam);
    const std::string utf8 = wideToUtf8(notice->status);
    const bool refresh = companionShouldRefreshAfterAction(notice->success);
    delete notice;
    leaveBusy(state);
    setActivity(state, utf8.c_str());
    if (refresh)
    {
        startRefresh(hwnd, state);
    }
}

void onTrayIcon(HWND hwnd, LPARAM lParam)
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

void drainQueuedHeapMessages(HWND hwnd)
{
    MSG message = {};
    while (PeekMessageW(&message, hwnd, kMsgSnapshotReady, kMsgClearBusy, PM_REMOVE) != 0)
    {
        if (message.message == kMsgSnapshotReady && message.lParam != 0)
        {
            delete reinterpret_cast<CompanionLiveSnapshot*>(message.lParam);
        }
        else if (message.message == kMsgActionDone && message.lParam != 0)
        {
            delete reinterpret_cast<CompanionActionNotice*>(message.lParam);
        }
    }
}

LRESULT colorLogonCheckbox(CompanionDialogState& state, WPARAM wParam, LPARAM lParam)
{
    if (reinterpret_cast<HWND>(lParam) != state.startWithWindows)
    {
        return 0;
    }
    const HDC hdc = reinterpret_cast<HDC>(wParam);
    SetBkColor(hdc, GetSysColor(COLOR_WINDOW));
    SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));
    return reinterpret_cast<LRESULT>(GetSysColorBrush(COLOR_WINDOW));
}

LRESULT colorFactsPanel(CompanionDialogState& state, WPARAM wParam, LPARAM lParam)
{
    if (reinterpret_cast<HWND>(lParam) != state.facts || state.panelBrush == nullptr)
    {
        return 0;
    }
    const HDC hdc = reinterpret_cast<HDC>(wParam);
    SetBkColor(hdc, companionPanelColor());
    SetTextColor(hdc, RGB(32, 32, 32));
    return reinterpret_cast<LRESULT>(state.panelBrush);
}

struct CompanionDispatch
{
    HWND hwnd = nullptr;
    CompanionDialogState* state = nullptr;
    UINT msg = 0;
    WPARAM wParam = 0;
    LPARAM lParam = 0;
};

bool handlePostedJob(const CompanionDispatch& job)
{
    HWND hwnd = job.hwnd;
    CompanionDialogState& state = *job.state;
    if (job.msg == kMsgSnapshotReady)
    {
        onSnapshotReady(hwnd, state, job.lParam);
        return true;
    }
    if (job.msg == kMsgActionDone)
    {
        onActionDone(hwnd, state, job.lParam);
        return true;
    }
    if (job.msg == kMsgClearBusy)
    {
        leaveBusy(state);
        setActivity(state, kCompanionActivityUpdateFailed);
        return true;
    }
    if (job.msg == kMsgTrayIcon)
    {
        onTrayIcon(hwnd, job.lParam);
        return true;
    }
    if (job.msg == kMsgShowFromOtherInstance)
    {
        showCompanionWindowCentered(hwnd);
        return true;
    }
    return false;
}

bool handleWindowJob(const CompanionDispatch& job)
{
    HWND hwnd = job.hwnd;
    CompanionDialogState& state = *job.state;
    if (job.msg == WM_COMMAND)
    {
        onCommand(hwnd, state, LOWORD(job.wParam));
        return true;
    }
    if (job.msg == WM_CLOSE)
    {
        ShowWindow(hwnd, SW_HIDE);
        return true;
    }
    if (job.msg == WM_DESTROY)
    {
        drainQueuedHeapMessages(hwnd);
        if (state.trayAdded)
        {
            removeCompanionTrayIcon(hwnd);
        }
        destroyCompanionDialogChrome(state);
        HWND owner = GetWindow(hwnd, GW_OWNER);
        delete job.state;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        if (owner != nullptr)
        {
            DestroyWindow(owner);
        }
        PostQuitMessage(0);
        return true;
    }
    return false;
}

LRESULT dispatchCompanionMessage(const CompanionDispatch& job)
{
    if (handlePostedJob(job) || handleWindowJob(job))
    {
        return 0;
    }
    if (job.msg == WM_DRAWITEM)
    {
        drawCompanionFactsPanel(*job.state, *reinterpret_cast<DRAWITEMSTRUCT*>(job.lParam));
        return TRUE;
    }
    if (job.msg == WM_CTLCOLORSTATIC || job.msg == WM_CTLCOLORBTN)
    {
        const LRESULT logon = colorLogonCheckbox(*job.state, job.wParam, job.lParam);
        if (logon != 0)
        {
            return logon;
        }
        const LRESULT brush = colorFactsPanel(*job.state, job.wParam, job.lParam);
        if (brush != 0)
        {
            return brush;
        }
    }
    return DefWindowProcW(job.hwnd, job.msg, job.wParam, job.lParam);
}
} // namespace

void initializeCompanionWindow(HWND hwnd, HINSTANCE instance)
{
    auto* created = new CompanionDialogState();
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(created));
    layoutCompanionControls(hwnd, *created, instance);
    std::string logonError;
    syncCompanionLogonRegistration(logonError);
    syncLogonCheckbox(*created);
    sizeCompanionToContent(hwnd, *created);
    created->trayAdded = addCompanionTrayIcon(hwnd);
    startRefresh(hwnd, *created);
}

LRESULT CALLBACK companionWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_CREATE)
    {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        initializeCompanionWindow(hwnd, create->hInstance);
        return 0;
    }
    auto* state = reinterpret_cast<CompanionDialogState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (state == nullptr)
    {
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    CompanionDispatch job;
    job.hwnd = hwnd;
    job.state = state;
    job.msg = msg;
    job.wParam = wParam;
    job.lParam = lParam;
    return dispatchCompanionMessage(job);
}
