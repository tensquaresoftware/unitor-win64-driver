---
title: '8.1 Companion status and recovery without PowerShell'
type: 'feature'
created: '2026-08-25'
status: 'done'
baseline_commit: '6b68fabb42691c5c638c26f2553af6ab33da8900'
review_loop_iteration: 2
context:
  - '{project-root}/_bmad-output/implementation-artifacts/epic-8-context.md'
  - '{project-root}/conventions.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** On Windows 11, a stuck Bridge or sick Windows MIDI leaves the musician with reboot (user guide) or Administrator PowerShell (lab). There is no glanceable health view and no in-app rescue.

**Approach:** Ship a small native companion next to Bridge that shows session OK / session failed / Windows MIDI stuck / ports present, and offers restart session, repair Windows MIDI (UAC only if Windows requires it), and a USB unplug/replug reminder — without a terminal.

## Boundaries & Constraints

**Always:**
- Win11 / Windows MIDI Services. Show four labeled facts together: session OK, session failed, Windows MIDI stuck, ports present.
- Rescue without PowerShell: stop Bridge, then **one** `--start-session --midi-backend=wms` (no `--auto-session`, no `--dev-zadig`). Repair MIDI = one-shot midisrv restart behind UAC (cancel = honest fail). USB reminder is copy, not unplug automation.
- Companion observes and requests recovery only — no virtual-port create/destroy, no **Bridge** Auto-Start register (`UnitorMt4BridgeAutoStart`), no Windows service. Musician-owned **Start with Windows** may write a separate HKCU Run value `UnitorMt4Companion` with `--tray`.
- MIDI enum bounded (~20 s). A running midisrv process is not health. One reset, then one Bridge start — no loops.
- Win11 Setup ships the exe beside Bridge + Start Menu shortcut. Win11 EN+FR guides lead with the companion; reboot is last-resort. English in C++; no French in sources.

**Ask First:**
- Public display name other than **Unitor MT4 Companion** / `Mt4Companion.exe`.
- Shipping the companion on the Win10 virtualMIDI Setup.
- New Bridge IPC / `--status` protocol (prefer out-of-process probes first).
- Tray-only UI, JUCE, or a packaged Python app.

**Never:**
- Excuse an unfixed session death, or treat `--auto-session` / hot-plug as the rescue.
- Second **Bridge** Auto-Start task/Run key; companion-owned WMS ports; rewrite midisrv; kernel driver.
- Heavy JUCE; packaged Python community binary; Admin PowerShell as the only recovery path.
- Aggressive Bridge relaunch loops; infinite MIDI enum wait; reboot as the primary Win11 recovery once the companion ships.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Session healthy | Bridge running; MT4 In/Out names in enum before timeout | Session OK + ports present; MIDI stuck off | N/A |
| Session dead | No Bridge.exe, or process exited | Session failed; restart enabled | Do not spawn a second Bridge until stop completes |
| MIDI stuck | Enum exceeds timeout (midisrv process may still run) | Windows MIDI stuck; repair enabled | Fail closed on hang; never wait forever |
| Ports absent | Enum returns quickly with no `MT4 In`/`MT4 Out` | Ports present off; other facts still shown | N/A |
| Restart | Musician clicks restart | Stop current Bridge, then **one** `--start-session --midi-backend=wms` | If stop fails, do not start another; show English error |
| Repair MIDI | Musician clicks repair | UAC if required; Restart-Service midisrv (fallback Stop-Process + Start-Service); refresh | UAC cancel / fail: honest message; no loop |
| USB reminder | Click reminder, or USB absent | Unplug/replug + DAW rescan; reboot is not the USB fix | N/A |
| UAC declined | Repair requested; elevation refused | Stay non-admin; honest fail | Reboot stays last-resort in the guide |
| Auto-Start present | Task `UnitorMt4BridgeAutoStart` already registered | Companion does not register/unregister | Restart still stop-then-one-start |

</frozen-after-approval>

## Code Map

- `CMakeLists.txt` (~L200–202) + `tools/midi-path-harness/CMakeLists.txt` -- second Win32 exe pattern. Add `tools/mt4-companion` the same way; do not fold into `Bridge`.
- **Create** `tools/mt4-companion/` -- Win32 dialog `Mt4Companion.exe`, PascalCase sources, HWND-free classifier for headless tests.
- `src/App/Main.cpp` (`dispatchBridgeFlags` ~L346–372) -- spawn existing `--start-session` / `--probe-usb`; no `--status` unless Ask First.
- `src/App/MidiSessionCli.cpp` (~L144–171) -- rescue is `runMt4MidiSession`, not `--auto-session` (900 s USB wait).
- `src/App/AutoStartRegistration.cpp` (~L18–28, name `UnitorMt4BridgeAutoStart`) -- read-only; companion must not re-register.
- `src/App/Mt4WinUsbPresence.h` -- USB via `Bridge.exe --probe-usb`, do not link Usb into the companion.
- `src/Midi/WmsMidiBackendPorts.cpp` -- enumerate existing WMS names only; never CreatePortSet.
- `src/Device/DeviceSessionManager.cpp` (`formatPortDisplayName` ~L5–20) -- needles `MT4 In N` / `MT4 Out N`. Session failed = no Bridge process (stdout needles optional).
- `scripts/lab/lab_midi_common.py` -- **logic reuse, not ship**: timeout L33, `midisrv_status` L93–134, `apply_midisrv_reset_once` L144–198, `start_one_clean_wms_bridge` L493–514.
- `docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/README.md` -- enum can hang while midisrv still Running.
- `installer/public-installer.iss` ([Files] ~L110–116, [Icons] ~L118–121) -- Win11 flavor only: `Mt4Companion.exe` + Start Menu shortcut.
- `docs/user/unitor-mt4-bridge-win11-wms-user-guide.md` (~L225–241) + FR mirror -- companion first; reboot last-resort; USB section unchanged in spirit.

## Tasks & Acceptance

**Execution:**
- [x] `CMakeLists.txt` + `tools/mt4-companion/` -- add Win32 `Mt4Companion` (status classifier, bounded native MIDI enum, process/service probes, dialog, restart/repair/reminder). Headless Catch2 (or equivalent) for the classifier I/O matrix; no HWND in those tests.
- [x] `installer/public-installer.iss` -- Win11 flavor ships `Mt4Companion.exe` beside Bridge and a Start Menu shortcut; Win10 flavor unchanged.
- [x] `docs/user/unitor-mt4-bridge-win11-wms-user-guide.md` + FR mirror -- companion is the stuck-MIDI path; reboot last-resort; USB reminder matches the dialog; no Admin PowerShell as the musician path.
- [x] `scripts/quality/lint-touched.py` -- touched C++ (and any new Python, none expected) meets conventions §3.

**Acceptance Criteria:**
- Given a running or failed WMS Bridge session on Win11, when the musician opens the companion, then they see session OK, session failed, Windows MIDI stuck, and ports present as distinct facts.
- Given a blocked or dead session, when they use companion actions, then they can restart the session, repair Windows MIDI / midisrv with elevation only if Windows requires it, and see a USB unplug/replug reminder — without PowerShell.
- Given Auto-Start already registered, when the companion runs, then it does not create a second session host or Auto-Start registration, and it does not create virtual ports.
- Given Win11 Setup, when install finishes, then the companion is launchable from the Start Menu next to Bridge.

### Review Findings

Chunk 1 (status + recovery engine), 2026-08-25.

- [x] [Review][Decision] USB line while Bridge is running — Resolved 2026-08-25: keep inference (Bridge running = USB connected; do not `--probe-usb` while Bridge owns the device). Dismissed, no code change.
- [x] [Review][Decision] Refresh after a restart that stopped Bridge then failed to start — Resolved 2026-08-25: refresh facts only when stop succeeded; keep the error text. Becomes patch.
- [x] [Review][Decision] Port names via WinMM instead of WMS/WinRT — Resolved 2026-08-25: keep WinMM for V1. Dismissed, no API switch.

- [x] [Review][Patch] Treat only a real enum timeout as Windows MIDI stuck [`tools/mt4-companion/CompanionMidiEnum.cpp:75`]
- [x] [Review][Patch] Refresh status after a restart whose stop succeeded, even if start failed; keep the error [`tools/mt4-companion/CompanionRecovery.cpp:91`]
- [x] [Review][Patch] Do not count midisrv repair success on ALREADY_RUNNING after a failed stop [`tools/mt4-companion/CompanionMidisrv.cpp:102`]
- [x] [Review][Patch] Missing Bridge.exe is USB unknown, not unplugged [`tools/mt4-companion/CompanionUsbProbe.cpp:16`]
- [x] [Review][Patch] Fail Bridge stop when the image path cannot be confirmed [`tools/mt4-companion/CompanionBridgeProcess.cpp:110`]
- [x] [Review][Patch] Do not send Ctrl+C if this process failed to ignore it [`tools/mt4-companion/CompanionBridgeProcess.cpp:69`]
- [x] [Review][Patch] Honor MIDI-enum WriteFile failures instead of exiting 0 [`tools/mt4-companion/CompanionMidiEnum.cpp:36`]
- [x] [Review][Patch] Do not silently skip devices whose WinMM caps query fails [`tools/mt4-companion/CompanionMidiEnum.cpp:13`]
- [x] [Review][Patch] Re-check whether Bridge is running after the bounded MIDI enum [`tools/mt4-companion/CompanionSnapshot.cpp:10`]
- [x] [Review][Patch] Wait for midisrv processes to exit after TerminateProcess [`tools/mt4-companion/CompanionMidisrv.cpp:93`]
- [x] [Review][Patch] Add classifier coverage for In-only and Out-only port lists [`tools/mt4-companion/CompanionStatusTests.cpp:53`]
- [x] [Review][Patch] Drive sibling Bridge matching from kCompanionBridgeExeName [`tools/mt4-companion/CompanionBridgeProcess.cpp:56`]
- [x] [Review][Patch] Single 20 s MIDI-enum clock (seconds constant vs millisecond timeout) [`tools/mt4-companion/CompanionRecovery.h:10`]

Chunk 2 (window, notification-area icon, Start with Windows), 2026-08-25.

- [x] [Review][Decision] USB reminder as a clickable control — Resolved 2026-08-25: keep copy on the USB line and note; no extra button. Dismissed, no code change.

- [x] [Review][Patch] leaveBusy must restore Repair/Restart from last facts, not force both on [`tools/mt4-companion/CompanionDialog.cpp:203`]
- [x] [Review][Patch] Close must quit if the notification-area icon was not added [`tools/mt4-companion/CompanionDialog.cpp:338`]
- [x] [Review][Patch] Do not label Windows MIDI Services OK unless enum completed without timeout [`tools/mt4-companion/CompanionCopy.cpp:164`]
- [x] [Review][Patch] Roll back the Start with Windows preference if the HKCU Run write fails [`tools/mt4-companion/CompanionLogon.cpp:216`]
- [x] [Review][Patch] Show the logon-failed note when Start with Windows cannot be saved [`tools/mt4-companion/CompanionCopy.cpp:110`]
- [x] [Review][Patch] Update-failed copy must say Exit from the icon, not Close [`tools/mt4-companion/CompanionCopy.cpp:64`]
- [x] [Review][Patch] formatCompanionActivity must not concatenate a null detail [`tools/mt4-companion/CompanionCopy.cpp:208`]
- [x] [Review][Patch] Hidden child: fail if still running after terminate; do not inherit stdin [`tools/mt4-companion/CompanionHiddenChild.cpp:63`]
- [x] [Review][Patch] Free posted snapshot/notice heap if the window state is already gone [`tools/mt4-companion/CompanionDialog.cpp:413`]
- [x] [Review][Patch] Re-add the notification-area icon after Explorer restarts [`tools/mt4-companion/CompanionTray.cpp:24`]
- [x] [Review][Patch] Surface a failed logon sync at window init on the note [`tools/mt4-companion/CompanionDialog.cpp:398`]
- [x] [Review][Patch] Clamp leftover width so Repair/Restart cannot be created at zero width [`tools/mt4-companion/CompanionDialogLayout.cpp:155`]
- [x] [Review][Patch] Pump must use IsDialogMessage so Tab moves between the three controls [`tools/mt4-companion/CompanionMain.cpp:68`]
- [x] [Review][Patch] Catch2: busy-leave enablement, logon-failed note, WMS unknown label, --tray show vs hide helper [`tools/mt4-companion/CompanionStatusTests.cpp:8`]

Chunk 3 (Win11 installer, Start Menu, guides), 2026-08-25.

- [x] [Review][Decision] Companion sign-in register as a hard Setup gate — Resolved 2026-08-25: keep Win11 Setup success if `--register-logon` fails; success page must not promise the clock icon unless register succeeded. Becomes patch (success page).

- [x] [Review][Patch] Packaging contract must match ISS `{#MyCompanionExeName}` and pin `--register-logon` / uninstall `UnitorMt4Companion` [`scripts/packaging/verify-installer-contract.py:37`]
- [x] [Review][Patch] Win11 success page must mention Companion and promise sign-in icon only if logon register succeeded [`installer/public-installer.iss:573`]
- [x] [Review][Patch] Win10 flavor must remove leftover Companion exe, shortcut, and sign-in Run value [`installer/public-installer.iss:91`]
- [x] [Review][Patch] Win11 EN/FR must not relaunch Bridge after Companion Restart (second session) [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:156`]
- [x] [Review][Patch] Ready-page running warning must include Companion on Win11 [`installer/public-installer.iss:287`]
- [x] [Review][Patch] Last-resort reboot copy: open Companion after sign-in, not only Bridge [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:237`]
- [x] [Review][Patch] USB “not seen” guide honesty: companion infers connected while Bridge runs [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:235`]
- [x] [Review][Patch] Unregister Auto-Start does not stop Companion Start with Windows — say so in EN/FR [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:108`]
- [x] [Review][Patch] Other Windows accounts can keep Companion logon after uninstall — document cleanup [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:110`]
- [x] [Review][Patch] CI merge-gate echo must mention Companion tests, not only BridgeTests [`.github/workflows/windows-build.yml:116`]

Chunk 4 (review loop 2, uncommitted patches), 2026-08-26.

- [x] [Review][Defer] Live snapshot / USB probe / enum spawn stay outside Catch2 [`tools/mt4-companion/CMakeLists.txt:71`] — deferred, pre-existing HWND-free test split
- [x] [Review][Defer] PostMessage-fail busy-clear can replace a logon note with update-failed [`tools/mt4-companion/CompanionDialog.cpp:281`] — deferred, pre-existing rare queue-full path

- [x] [Review][Patch] Keep Restart/Repair and logon notes across snapshot refresh; restore Ready after a successful checkbox save [`tools/mt4-companion/CompanionDialog.cpp:45`]
- [x] [Review][Patch] Enum timeout must stay MIDI stuck when the child survives terminate [`tools/mt4-companion/CompanionMidiEnum.cpp:86`]
- [x] [Review][Patch] Terminate the hidden child if WaitForSingleObject fails [`tools/mt4-companion/CompanionHiddenChild.cpp:146`]
- [x] [Review][Patch] Repair must StartService when no midisrv process remains; do not treat ALREADY_RUNNING as success after a failed stop [`tools/mt4-companion/CompanionMidisrv.cpp:122`]
- [x] [Review][Patch] Uncheck Start with Windows: restore Run if the preference write fails [`tools/mt4-companion/CompanionLogon.cpp:230`]
- [x] [Review][Patch] Session-failed note must not lose to USB-unknown [`tools/mt4-companion/CompanionCopy.cpp:98`]
- [x] [Review][Patch] Show the window if the notification-area icon cannot be restored [`tools/mt4-companion/CompanionDialog.cpp:347`]
- [x] [Review][Patch] Win11 EN/FR: MIDI unknown line; leftover Start entry how-to [`docs/user/unitor-mt4-bridge-win11-wms-user-guide.md:229`]
- [x] [Review][Patch] Contract must pin success-note GCompanionLogonOk arms and Remove-ItemProperty UnitorMt4Companion [`scripts/packaging/verify-installer-contract.py:42`]
- [x] [Review][Patch] Catch2: refresh activity, timeout-despite-kill, quit-on-close, logon disable rollback [`tools/mt4-companion/CompanionStatusTests.cpp:64`]
- [x] [Review][Patch] CI ctest step name must mention Companion tests [`.github/workflows/windows-build.yml:102`]

## Spec Change Log

- 2026-08-26: Code review loop 2 — keep Restart/Repair error across refresh; hung MIDI enum stays Repair; midisrv StartService when no process; ALREADY_RUNNING after failed stop is not success; Start with Windows uncheck restores Run; session-failed note before USB-unknown.
- 2026-08-25: Code review chunk 3 — installer success page tells the truth about the clock icon; Win10 flavor drops leftover Companion; Win11 guides use Companion Restart only (no second Bridge launch); Unregister Auto-Start vs Start with Windows spelled out.
- 2026-08-25: Code review chunk 2 — Repair stays gated on stuck MIDI after a failed action; Close quits if the tray icon is missing; WMS is not labeled OK until enum completes; Start with Windows rolls back the preference if HKCU Run fails; USB reminder stays copy-only.
- 2026-08-25: Presentation only (musician request). Compact window, equal button margins, Inputs/Outputs bullets, USB states connected/not seen/unknown, activity line **Companion:** in the same panel (no separate Ready bar), gray panel fill, Restart Bridge Session / Repair Windows MIDI Service. Notification-area icon; close hides the window (Exit from the icon menu). Frozen intent facts unchanged.
- 2026-08-25: Musician request — **Start with Windows** (default on). Sign-in shows the notification-area icon only; Start Menu still opens the window. Separate HKCU Run `UnitorMt4Companion` + `--tray`; must not register Bridge Auto-Start. Frozen Bridge Auto-Start boundary unchanged.

## Design Notes

Small **window** (not tray V1): four status lines + Restart session / Repair Windows MIDI / USB reminder. Native C++17 Win32, same toolchain as Bridge — not JUCE, not Python.

Restart recipe: graceful stop of `Bridge.exe` in `{app}` / sibling folder, then **one** spawn `--start-session --midi-backend=wms`. MIDI stuck = enum timeout (~20 s), **not** spawn/exit failure and **not** “midisrv process exists.” Repair = UAC-wrapped copy of `apply_midisrv_reset_once`, then refresh. Enum via WinMM on a worker with timeout (V1); WMS/WinRT remains optional if lab names diverge. Restart keeps the error text and refreshes facts when stop succeeded.

## Verification

**Commands:**
- `cmake --build --preset debug --target Mt4Companion` -- expected: `Mt4Companion.exe` builds
- Companion Catch2 (or CMake test target) -- expected: I/O matrix classifier cases pass
- `python scripts/quality/lint-touched.py` -- expected: exit 0 on the companion diff

**Manual checks (if no CLI):**
- Win11: Bridge up → OK + ports; Bridge gone → session failed; hung enum → MIDI stuck; Repair UAC then refresh; Restart = one session; USB reminder does not reboot; Start Menu shortcut on win11-wms Setup only.

## Suggested Review Order

**Entry and four facts**

- Hidden flags for elevated repair and timed MIDI enum; otherwise the window.
  [`CompanionMain.cpp:63`](../../tools/mt4-companion/CompanionMain.cpp#L63)

- Session OK / failed / MIDI stuck / ports present from process + bounded enum.
  [`CompanionStatus.cpp:3`](../../tools/mt4-companion/CompanionStatus.cpp#L3)

- Window paints those four facts and the three rescue buttons.
  [`CompanionDialog.cpp:108`](../../tools/mt4-companion/CompanionDialog.cpp#L108)

**Rescue actions**

- Stop then exactly one `--start-session --midi-backend=wms`; no second start on stop fail.
  [`CompanionRecovery.cpp:5`](../../tools/mt4-companion/CompanionRecovery.cpp#L5)

- Repair failures stay on screen; restart refreshes facts if stop succeeded (error kept).
  [`CompanionDialog.cpp:281`](../../tools/mt4-companion/CompanionDialog.cpp#L281)

- Try midisrv reset in-process; UAC only if that is not enough.
  [`CompanionMidisrv.cpp:208`](../../tools/mt4-companion/CompanionMidisrv.cpp#L208)

**Win11 shipping**

- Companion exe and Start Menu shortcut on the Windows 11 flavor only.
  [`public-installer.iss:122`](../../installer/public-installer.iss#L122)

- Stuck-MIDI path is the companion; reboot is last-resort.
  [`unitor-mt4-bridge-win11-wms-user-guide.md:225`](../../docs/user/unitor-mt4-bridge-win11-wms-user-guide.md#L225)

**Peripherals**

- Classifier and recovery matrix, including start-fail and UAC-cancel.
  [`CompanionStatusTests.cpp:7`](../../tools/mt4-companion/CompanionStatusTests.cpp#L7)

- Second Win32 exe next to Bridge, not folded into the Bridge target.
  [`CMakeLists.txt:200`](../../CMakeLists.txt#L200)
