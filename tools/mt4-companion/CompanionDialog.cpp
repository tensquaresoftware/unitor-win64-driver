#include "CompanionDialog.h"

#include "CompanionRecovery.h"
#include "CompanionSnapshot.h"
#include "CompanionWin32Host.h"
#include "CompanionWinUtil.h"

#include <commctrl.h>
#include <string>
#include <thread>

namespace
{
const UINT kMsgSnapshotReady = WM_APP + 1;
const UINT kMsgActionDone = WM_APP + 2;
const UINT kMsgClearBusy = WM_APP + 3;
const int kWindowWidth = kCompanionWindowWidth;
const int kWindowHeight = kCompanionWindowHeight;
const int kMargin = 16;
const int kLineHeight = 26;
const int kButtonWidth = 140;
const int kButtonHeight = 28;
const int kIdSessionOk = 101;
const int kIdSessionFailed = 102;
const int kIdMidiStuck = 103;
const int kIdPortsPresent = 104;
const int kIdRestart = 201;
const int kIdRepair = 202;
const int kIdUsb = 203;
const int kIdStatus = 204;

struct CompanionDialogState
{
    HWND sessionOk = nullptr;
    HWND sessionFailed = nullptr;
    HWND midiStuck = nullptr;
    HWND portsPresent = nullptr;
    HWND restart = nullptr;
    HWND repair = nullptr;
    HWND usb = nullptr;
    HWND status = nullptr;
    bool busy = false;
};

struct CompanionActionNotice
{
    std::wstring status;
    bool success = false;
    bool showUsbReminder = false;
};

HWND createLabel(HWND parent, int id, int y, HINSTANCE instance)
{
    return CreateWindowExW(
        0,
        L"STATIC",
        L"",
        WS_CHILD | WS_VISIBLE,
        kMargin,
        y,
        kWindowWidth - kMargin * 2,
        kLineHeight,
        parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance,
        nullptr);
}

struct CompanionButtonSpec
{
    HWND parent = nullptr;
    int id = 0;
    int x = 0;
    const wchar_t* title = nullptr;
    HINSTANCE instance = nullptr;
};

HWND createButton(const CompanionButtonSpec& spec)
{
    const int y = kWindowHeight - 88;
    return CreateWindowExW(
        0,
        L"BUTTON",
        spec.title,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP,
        spec.x,
        y,
        kButtonWidth,
        kButtonHeight,
        spec.parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(spec.id)),
        spec.instance,
        nullptr);
}

void setLabel(HWND hwnd, const wchar_t* name, bool on)
{
    std::wstring text = name;
    text += on ? L": Yes" : L": No";
    SetWindowTextW(hwnd, text.c_str());
}

void setStatus(HWND hwnd, const wchar_t* text)
{
    SetWindowTextW(hwnd, text);
}

void applyFactsToUi(CompanionDialogState& state, const CompanionLiveSnapshot& live)
{
    setLabel(state.sessionOk, L"Session OK", live.facts.sessionOk);
    setLabel(state.sessionFailed, L"Session failed", live.facts.sessionFailed);
    setLabel(state.midiStuck, L"Windows MIDI stuck", live.facts.windowsMidiStuck);
    setLabel(state.portsPresent, L"Ports present", live.facts.portsPresent);
    EnableWindow(state.restart, companionRestartEnabled(live.facts) ? TRUE : FALSE);
    EnableWindow(state.repair, companionRepairEnabled(live.facts) ? TRUE : FALSE);
    EnableWindow(state.usb, TRUE);
    if (usbReminderShouldLead(live.usb))
    {
        setStatus(state.status, utf8ToWide(kUsbReminderText).c_str());
        return;
    }
    setStatus(state.status, L"Ready.");
}

void setBusy(CompanionDialogState& state, bool busy, const wchar_t* status)
{
    state.busy = busy;
    EnableWindow(state.restart, busy ? FALSE : TRUE);
    EnableWindow(state.repair, busy ? FALSE : TRUE);
    EnableWindow(state.usb, busy ? FALSE : TRUE);
    setStatus(state.status, status);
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

void postActionNotice(HWND hwnd, const std::string& utf8, bool success, bool showUsb)
{
    auto* heap = new CompanionActionNotice;
    heap->status = utf8ToWide(utf8);
    heap->success = success;
    heap->showUsbReminder = showUsb;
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
    setBusy(state, true, L"Checking session and MIDI...");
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
    setBusy(state, true, L"Restarting the Bridge session...");
    std::thread([hwnd]() {
        Win32CompanionSessionHost host;
        std::string error;
        const bool ok = restartBridgeOnce(host, error);
        postActionNotice(
            hwnd,
            companionPostedActionText(ok, error, kRestartSuccessMessage),
            ok,
            false);
    }).detach();
}

void startRepair(HWND hwnd, CompanionDialogState& state)
{
    if (state.busy)
    {
        return;
    }
    setBusy(state, true, L"Repairing Windows MIDI...");
    std::thread([hwnd]() {
        Win32CompanionMidiRepair repair;
        std::string error;
        const CompanionRepairOutcome outcome = repairWindowsMidiOnce(repair, error);
        const bool ok = outcome == CompanionRepairOutcome::Succeeded;
        postActionNotice(
            hwnd,
            companionPostedActionText(ok, error, kRepairSuccessMessage),
            ok,
            false);
    }).detach();
}

void showUsbReminder(HWND hwnd)
{
    MessageBoxW(hwnd, utf8ToWide(kUsbReminderText).c_str(), utf8ToWide(kCompanionProductName).c_str(), MB_OK | MB_ICONINFORMATION);
}

void layoutControls(HWND hwnd, CompanionDialogState& state, HINSTANCE instance)
{
    int y = kMargin;
    state.sessionOk = createLabel(hwnd, kIdSessionOk, y, instance);
    y += kLineHeight;
    state.sessionFailed = createLabel(hwnd, kIdSessionFailed, y, instance);
    y += kLineHeight;
    state.midiStuck = createLabel(hwnd, kIdMidiStuck, y, instance);
    y += kLineHeight;
    state.portsPresent = createLabel(hwnd, kIdPortsPresent, y, instance);
    CompanionButtonSpec restartSpec{hwnd, kIdRestart, kMargin, L"Restart session", instance};
    CompanionButtonSpec repairSpec{
        hwnd, kIdRepair, kMargin + kButtonWidth + 8, L"Repair Windows MIDI", instance};
    CompanionButtonSpec usbSpec{
        hwnd, kIdUsb, kMargin + (kButtonWidth + 8) * 2, L"USB reminder", instance};
    state.restart = createButton(restartSpec);
    state.repair = createButton(repairSpec);
    state.usb = createButton(usbSpec);
    state.status = CreateWindowExW(
        0,
        L"STATIC",
        L"",
        WS_CHILD | WS_VISIBLE,
        kMargin,
        kWindowHeight - 52,
        kWindowWidth - kMargin * 2,
        36,
        hwnd,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(kIdStatus)),
        instance,
        nullptr);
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
    if (id == kIdUsb)
    {
        showUsbReminder(hwnd);
    }
}

void leaveBusy(CompanionDialogState& state)
{
    state.busy = false;
    EnableWindow(state.restart, TRUE);
    EnableWindow(state.repair, TRUE);
    EnableWindow(state.usb, TRUE);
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
    const std::wstring status = notice->status;
    const bool refresh = companionShouldRefreshAfterAction(notice->success);
    if (notice->showUsbReminder)
    {
        showUsbReminder(hwnd);
    }
    delete notice;
    leaveBusy(state);
    SetWindowTextW(state.status, status.c_str());
    if (refresh)
    {
        startRefresh(hwnd, state);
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

struct CompanionDispatch
{
    HWND hwnd = nullptr;
    CompanionDialogState* state = nullptr;
    UINT msg = 0;
    WPARAM wParam = 0;
    LPARAM lParam = 0;
};

LRESULT dispatchCompanionMessage(const CompanionDispatch& job)
{
    HWND hwnd = job.hwnd;
    CompanionDialogState& state = *job.state;
    if (job.msg == WM_COMMAND)
    {
        onCommand(hwnd, state, LOWORD(job.wParam));
        return 0;
    }
    if (job.msg == kMsgSnapshotReady)
    {
        onSnapshotReady(hwnd, state, job.lParam);
        return 0;
    }
    if (job.msg == kMsgActionDone)
    {
        onActionDone(hwnd, state, job.lParam);
        return 0;
    }
    if (job.msg == kMsgClearBusy)
    {
        leaveBusy(state);
        setStatus(state.status, L"Could not update the window.");
        return 0;
    }
    if (job.msg == WM_DESTROY)
    {
        drainQueuedHeapMessages(hwnd);
        delete job.state;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, job.msg, job.wParam, job.lParam);
}
} // namespace

LRESULT CALLBACK companionWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_CREATE)
    {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        auto* created = new CompanionDialogState();
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(created));
        layoutControls(hwnd, *created, create->hInstance);
        startRefresh(hwnd, *created);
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
