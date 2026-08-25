---
title: '7.1 Keep WMS Bridge session alive during librarian and DAW use'
type: 'bugfix'
created: '2026-08-25'
status: 'done'
baseline_commit: '27345e047c8148623863af61d01343e5a529e29b'
review_loop_iteration: 1
context:
  - '{project-root}/_bmad-output/implementation-artifacts/epic-7-context.md'
  - '{project-root}/docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/README.md'
  - '{project-root}/conventions.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** On Win11 + WMS, a live Bridge session can die during normal Matrix-Control librarian use and during a Live + MIDI-OX notes loop, leaving the MT4 in Patch mode and Windows MIDI stuck — so a musician must restart the Bridge (and often midisrv) for work that should just keep running.

**Approach:** Capture the death on a durable Bridge log (need the `MIDI I/O pump failed` line when that path fires), decide which errors must still kill the session versus log/drop/survive for librarian-normal traffic, apply a **minimal** Bridge change if the evidence supports it, then retest Next Patch and a short multi-client notes loop. If not yet fixable, close with a dated diagnostic and plan — never by `--auto-session` alone.

## Boundaries & Constraints

**Always:**
- Start with live `--start-session --dev-zadig --midi-backend=wms` and tee capture (`scripts/lab/start-bridge-wms-tee.ps1` or equivalent stdout+stderr file). Do not guess the 2026-08-25 sub-path without a new log line.
- Librarian-normal errors must not require restarting the Bridge. True transport death (USB/ReadBulk/WriteBulk gone, session not running) may still fail closed and print a clear English reason.
- Retest only Matrix-Control Next Patch (checklist vector `#2`) and a short Live + MIDI-OX notes loop (multiclient row 4 sustained). Credit 6.3 stamps; do not replay mid/bank/long, notes/CC, or the rest of the Validation Matrix.
- After a death, use the existing midisrv reset procedure (one reset, one clean Bridge) before retry — no aggressive relaunch loops.
- English artifacts; chat FR; commit only on request; `lint-touched.py` green on any C++/Python diff. Honest Fail if the session still dies.

**Ask First:**
- Which exact `recordPumpFailure` sites switch from kill-session to log/drop/survive once the captured line is known.
- Changing WMS `SendToHost` BufferFull retry (200×1 ms) or partial-send policy.
- Treating a diagnostic-only close (dated cause + plan, no Bridge change) as story done.
- Any `--auto-session` / hot-plug change presented as the 7.1 fix.

**Never:**
- Companion / tray UI (Epic 8).
- Replaying 6.3 Validation Matrix smokes “to be sure.”
- Tag/release v1.0.0; dual-MT4; Authenticode; virtualMIDI MSI; Matrix-Control Store sticky / Master-dump UI (other repo).
- ≥1 h longevity / clock / MTC as a hard gate.
- Rewriting WMS architecture, installer, or Auto-Start registration.
- Inventing a Pass. Masking death with hot-plug restart only.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Capture | Live Bridge + tee; Next Patch and/or short C3 loop | Durable log; on death, stderr line (`MIDI I/O pump failed …` or `session ended unexpectedly`) plus Patch LED / midisrv notes | If no line, record that gap; do not invent the reason |
| Librarian survive | Evidence shows a non-transport error during Next Patch / notes | Session stays up; error logged; MT4 stays in Computer Mode | Do not fail-closed that class after agreement |
| Transport death | ReadBulk/WriteBulk/USB actually gone | Fail closed; English pump/session line; process may exit | Honest; then midisrv recovery if enum sticky |
| Auto-session | Pump fail under `--start-session` | Policy change in the pump/session path — not “use `--auto-session`” | Hot-plug is out of this story’s success |
| Unfixable | Repro + line, no safe survive split | Dated diagnostic + plan; story may Ask First to close without code | No fake Pass |

</frozen-after-approval>

## Code Map

Death chain: first `DeviceSession::recordPumpFailure` (`src/Device/DeviceSessionSupport.cpp`) latches the English reason, sets `stopPump_`, then prints **`MIDI I/O pump failed: …`** with flush (pre-pump hangs never hit this). The reader exits (`DeviceSessionDeviceHost.cpp` `readerLoop`). Ports stay up until the CLI 50 ms poll in `pollOneUnitOnce` (`src/App/MidiSessionMultiHostMatch.cpp`) prints a second line **`MIDI I/O pump failed (K=…): …`** or **`MIDI I/O session ended unexpectedly`**, both flushed, then `dropFailedUnits` → `Stop()`. `--start-session` sets `recoverHotPlug=false` (`MidiSessionCli.cpp`) so `runMultiUnitSessionLoop` (`MidiSessionMultiHostHotPlug.cpp`) exits **1**. Operator-killed Bridge also often logs `Bridge exited code=-1` — that is not a pump death.

Fail-closed call sites (touch only those a captured line names): `DeviceSessionDeviceHost.cpp` SendToHost overflow/fail, SysEx incomplete, ReadBulk failed; `DeviceSessionHostOutbound.cpp` outbound overflow, WriteBulk/encode fail; `DeviceSessionBulkInDeliver.cpp` oversized bulk IN, deliver-queue full, DecodeFromDevice; `DeviceSessionMatrixDump.cpp` short-dump rewrite fail. WMS BufferFull: `WmsMidiBackend.cpp` `sendUmpChunkWithRetry` (200 retries then `SendToHost` false → pump fail). Survive-already: short Matrix dump retry (`DeviceSessionMatrixDump.cpp`); WMS convert errors drop on cerr (`WmsMidiBackendHost.cpp`).

Lab: `scripts/lab/start-bridge-wms-tee.ps1` tees to gitignored `tests/lab-logs/wms-preflight-6-3/`. Needles: `scripts/lab/lab_midi_common.py` `BRIDGE_FAIL_NEEDLES` (includes `MIDI I/O pump failed` and `session ended unexpectedly`). Retest cells: `docs/tests/checklists/smoke-epic2-matrix-control-mt4.md` Win11 `#2`; `docs/tests/smoke-epic3-multiclient-mt4.md` row 4. Recovery: `docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/README.md`. `--auto-session` (`runMt4AutoSession`, `recoverHotPlug=true`) is **read-only**.

**Read-only unless the captured line isolates them:** `src/Protocol/`, `src/Profile/`, `src/Midi/WmsMidiBackend*.cpp` (except Ask First BufferFull), installer, Auto-Start, 6.3 credited checklists.

## Tasks & Acceptance

**Execution:**
- [x] Lab capture — morning tee hung after Emagic init (`bridge-matrix-control-20260825T140313.log`; no CreatePortSet / pump line). Afternoon live tee `bridge-matrix-control-20260825T142034.log` and late-afternoon `bridge-matrix-control-20260825T143934.log`: `MIDI I/O running`; **no** death / **no** `MIDI I/O pump failed`. Capsule: `../../docs/tests/lab-evidence/wms-session-7-1-2026-08-25/README.md`.
- [x] Classify + Ask First — no pump-fail / unexpected-end line on a dying session (do not guess morning Fail ×2 sites). Operator chose diagnostic close (option 3, 2026-08-25): keep fail-closed; no survive split.
- [x] Minimal Bridge change — policy **not** changed after agreement. Observability-only already in `5590ea4`: first `recordPumpFailure` prints `MIDI I/O pump failed: …` with flush (`DeviceSessionSupport.cpp`); CLI poll lines also flush.
- [x] Narrow retest — 2026-08-25 afternoon: Next Patch `#2` ×5 Pass + short Live + MIDI-OX C3. Late afternoon: Matrix-Control ×3 (5–7 Next Patch, mixed banks) + auto C3 Out2→In2 ~5.7 min held; `send_fail_msgs=0`. Honest: does **not** classify morning intermittent death.
- [x] Tracking — deferred-work 6.3 session-death note updated; `sprint-status.yaml` 7.1 follows review; `python scripts/quality/lint-touched.py` exit 0 (close also touched `DeviceSessionSupport.cpp` stop-before-print and `lab_midi_common.py` unexpected-end needle).

**Acceptance Criteria:**
- Given a live WMS `--start-session` with tee, when the session death is reproduced or a clean Next Patch + short notes loop is captured, then the durable log holds the stderr line (pump failed or unexpected end) or an explicit “no line” gap — never an invented reason.
- Given that evidence, when fail-closed vs survive is decided, then librarian-normal errors no longer kill the Bridge (if a safe split exists); USB/ReadBulk/WriteBulk death still fail closed with English text.
- Given the change or an Ask-First diagnostic close, when Next Patch `#2` and a short multi-client notes loop run, then the session does not die immediately, or the Fail is dated and honest — `--auto-session` is not the success path.

## Spec Change Log

- 2026-08-25: Lab capture no-line gap recorded (tee hung after Emagic init; never `MIDI I/O running`; no CreatePortSet / pump-fail line; enum TimeoutExpired). Observability-only Bridge print/flush of first pump failure; no survive-vs-fail-closed policy change.
- 2026-08-25 afternoon: Narrow retest held (Next Patch ×5 + short C3 loop); no death line. Story stays open (operator chose keep hunting later; no pump policy change).
- 2026-08-25 14:45 CEST: Operator Ask First **3** — diagnostic close (supersedes the afternoon “stays open” line). Late-afternoon tee held (MC ×3 Next Patch + auto C3 notes). Pump policy unchanged. No invented Pass.
- 2026-08-25 review patches: Code Map retargeted to `DeviceSessionSupport.cpp` (dual stderr lines); hung-start wording no longer guesses CreatePortSet; `stopPump_` stored before first-fail print; `BRIDGE_FAIL_NEEDLES` includes unexpected-end. KEEP: fail-closed policy, Ask First 3 diagnostic close, observability-only print/flush, no `--auto-session` as the fix.
- 2026-08-25 code review: Drop leftover CreatePortSet guess from the first changelog bullet; capsule distinguishes morning pre-pump hang from 6.3 mid-session death; pin unexpected-end hunt needle; tee watch line; Still-open vs standing constraint; tracking checkbox.

## Verification

**Commands:**
- `python scripts/quality/lint-touched.py` -- expected: exit 0 on any touched C++/Python.
- `python scripts/lab/test_lab_midi_midisrv_helpers.py` -- expected: pass, including `session ended unexpectedly` hunt needle.

**Manual checks:**
- Tee logs under `tests/lab-logs/wms-preflight-6-3/` — morning no-line hang; afternoon + 14:39 live sessions with **no** death line. Capsule `../../docs/tests/lab-evidence/wms-session-7-1-2026-08-25/README.md`.
- Next Patch `#2` + short notes: **held 2026-08-25 afternoon and 14:39** (does not classify morning intermittent death).
- `--auto-session` untouched as the product fix.
- Diagnostic close (Ask First 3): fail-closed kept; recapture pump-fail line if death returns.

## Suggested Review Order

**Pump observability (policy unchanged)**

- Latch stop first, then print the first English pump-fail line with flush.
  [`DeviceSessionSupport.cpp:20`](../../src/Device/DeviceSessionSupport.cpp#L20)

- CLI poll repeats the reason with unit `K=` and flushes both death lines.
  [`MidiSessionMultiHostMatch.cpp:22`](../../src/App/MidiSessionMultiHostMatch.cpp#L22)

**Lab hunt + diagnostic close**

- Dated no-line gap, held Next Patch/notes, and the recapture plan.
  [`README.md:5`](../../docs/tests/lab-evidence/wms-session-7-1-2026-08-25/README.md#L5)

- Hunt needles now include unexpected-end as well as pump-failed.
  [`lab_midi_common.py:22`](../../scripts/lab/lab_midi_common.py#L22)

### Review Findings

- [x] [Review][Patch] First spec changelog bullet still names a WMS CreatePortSet hang [`_bmad-output/implementation-artifacts/spec-7-1-wms-session-alive-librarian-daw.md:83`]
- [x] [Review][Patch] Capsule verdict lumps the morning pre-pump hang with 6.3 mid-session librarian deaths [`docs/tests/lab-evidence/wms-session-7-1-2026-08-25/README.md:7`]
- [x] [Review][Patch] No test pins that hunt needles include `session ended unexpectedly` [`scripts/lab/lab_midi_common.py:22`]
- [x] [Review][Patch] Suggested Review Order line anchors miss the flushed prints and the new needle [`_bmad-output/implementation-artifacts/spec-7-1-wms-session-alive-librarian-daw.md:107`]
- [x] [Review][Patch] WMS tee on-screen watch line omits the unexpected-end death line [`scripts/lab/start-bridge-wms-tee.ps1:25`]
- [x] [Review][Patch] Capsule “Still open” lists `--auto-session` as leftover work instead of a standing constraint [`docs/tests/lab-evidence/wms-session-7-1-2026-08-25/README.md:51`]
- [x] [Review][Patch] Execution checkbox claims no extra C++/Python on the diagnostic close [`_bmad-output/implementation-artifacts/spec-7-1-wms-session-alive-librarian-daw.md:74`]

