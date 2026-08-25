---
title: '8.1 Companion status and recovery without PowerShell'
type: 'feature'
created: '2026-08-25'
status: 'done'
baseline_commit: '6b68fabb42691c5c638c26f2553af6ab33da8900'
review_loop_iteration: 0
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

## Spec Change Log

- 2026-08-25: Presentation only (musician request). Compact window, equal button margins, Inputs/Outputs bullets, USB states connected/not seen/unknown, activity line **Companion:** in the same panel (no separate Ready bar), gray panel fill, Restart Bridge Session / Repair Windows MIDI Service. Notification-area icon; close hides the window (Exit from the icon menu). Frozen intent facts unchanged.
- 2026-08-25: Musician request — **Start with Windows** (default on). Sign-in shows the notification-area icon only; Start Menu still opens the window. Separate HKCU Run `UnitorMt4Companion` + `--tray`; must not register Bridge Auto-Start. Frozen Bridge Auto-Start boundary unchanged.

## Design Notes

Small **window** (not tray V1): four status lines + Restart session / Repair Windows MIDI / USB reminder. Native C++17 Win32, same toolchain as Bridge — not JUCE, not Python.

Restart recipe: graceful stop of `Bridge.exe` in `{app}` / sibling folder, then **one** spawn `--start-session --midi-backend=wms`. MIDI stuck = enum timeout (~20 s), **not** “midisrv process exists.” Repair = UAC-wrapped copy of `apply_midisrv_reset_once`, then refresh. Enum via native WMS/WinRT (or MIDI App SDK already used by Bridge) on a worker with timeout.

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

- Failures stay on screen; success refreshes status.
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
