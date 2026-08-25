---
title: '6.3 Win11 Validation Matrix soak for WMS path'
type: 'feature'
created: '2026-08-21'
status: 'done'
baseline_commit: '2519b4f23b8cbc065a82acc45509a368208a7521'
review_loop_iteration: 0
context:
  - '{project-root}/_bmad-output/implementation-artifacts/epic-6-context.md'
  - '{project-root}/_bmad-output/specs/spec-unitor-win64-driver/validation-matrix.md'
  - '{project-root}/docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/README.md'
  - '{project-root}/conventions.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Win11 community claims still lack stamped Validation Matrix cells, even though the 2026-08-21 Win11 lab already proved short WMS hardware loads (Matrix mid / bank / long at 100%) and documented midisrv post-stop fragility — so replaying that pipe work would waste Monday.

**Approach:** Credit the 2026-08-21 short WMS harness results, then close only the remaining gaps: stamp Win11 checklist cells from credited evidence, run Matrix-Control GUI minimum vectors + Live/MIDI-OX multi-client if not yet stamped, rewrite WMS multi-client honesty, and add a thin operator pack that points at credited evidence first.

## Boundaries & Constraints

**Always:**
- Treat **2026-08-21 Win11 + WMS + MT4** short harness runs (Matrix mid / bank / long at 100%) as **credited pipe proof** — record them in checklists / lab-evidence; do **not** re-run as a 6.3 gate.
- Keep the midisrv post-stop caveat visible (`docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/`); recovery before any leftover lab.
- Stamp **Win11 WMS** cells for notes/CC when already observed (6.1 prep / same lab day) or re-smoke only if undocumented.
- Still require **Matrix-Control GUI** hard vectors `#1`–`#5` (+ `#7` if time) on Win11 WMS — harness ≠ Matrix-Control librarian UAT; optional `#6` bank may cite the credited harness bank Pass.
- Stamp **Live + MIDI-OX** multi-client on Win11 WMS; rewrite Epic 3 contract + Win11 guides so concurrency is not virtualMIDI-only; host exclusive-mode ≠ Bridge Fail.
- Create a thin operator guide: credited evidence → remaining holes only.
- Soft-echo / Mac control / Win10 virtualMIDI Passes never count as WMS Win11 stamps.
- English in technical artifacts; FR+EN when Win11 user guides change.

**Ask First:**
- Softening or removing the “~eight clients” Win11 claim if multi-client lab contradicts it.
- Making ≥1 h `wms-session-longevity-stress` or full clock/MTC DAW UAT a hard 6.3 close gate (default: out of minimum; leave blank if not run).
- Accepting harness-only stamps for any Matrix-Control GUI hard vector without opening Matrix-Control.
- Rewriting Architecture AD-8 beyond a WMS honesty addendum.

**Never:**
- Replaying mid/bank/long harness “for completeness” when 2026-08-21 already hit 100%.
- Treating overnight-combined `--with-bridge` restarts as the WMS longevity gate.
- Claiming 6.3 done while Win11 Matrix-Control GUI cells and multi-client WMS docs stay blank/virtualMIDI-only.
- New Bridge C++ as the primary deliverable (docs + stamps first; code only on approved Fail).
- Dual-MT4, Authenticode purchase, virtualMIDI MSI embed.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Credited pipe | 2026-08-21 mid/bank/long 100% under WMS | Checklist / evidence capsule cites date + backend; no re-run gate | If logs missing, note “operator-attested short-run credit” once |
| Notes/CC stamp | Prior Win11 WMS notes/CC observed | Epic 1 Win11 cells Pass with date/backend | Re-smoke only if never documented |
| Matrix-Control GUI | Vectors `#1`–`#5` via Matrix-Control on WMS ports | Win11 checklist Pass/Fail; no Bridge restart | Fail honest; `#6` may cite harness bank |
| Multi-client OK | Live + MIDI-OX same WMS ports | Win11 SM-7 stamped; contract/guides WMS-aware | Host exclusive → N/A quirk, not Bridge Fail |
| midisrv sticky | After Bridge stop, enum dead | Documented recovery before leftover lab | Do not invent Bridge teardown “fix” mid-story |

</frozen-after-approval>

## Code Map

- `docs/tests/lab-evidence/wms-midisrv-restart-2026-08-21/README.md` -- credited midisrv post-stop finding; link from operator guide.
- `_bmad-output/implementation-artifacts/spec-wms-session-longevity-stress.md` -- Intent states short mid/bank/long already 100% on WMS; ≥1 h still open (**not** 6.3 minimum unless Ask First).
- `_bmad-output/specs/spec-unitor-win64-driver/validation-matrix.md` -- locked hosts + SysEx vector IDs.
- `docs/tests/smoke-epic1-mt4.md` -- stamp Win11 WMS notes/CC from credited/observed lab (no blind full re-matrix).
- `docs/tests/checklists/smoke-mt4-sysex-matrix-mid.md` + bank/long peers -- stamp Win11 WMS from 2026-08-21 harness credit.
- `docs/tests/checklists/smoke-epic2-matrix-control-mt4.md` -- **remaining SysEx hole**: Matrix-Control GUI `#1`–`#5` Win11 cells still blank.
- `docs/tests/smoke-epic3-multiclient-mt4.md` -- Win10 Pass only; rewrite virtualMIDI-only contract; stamp Win11 WMS Live+MIDI-OX.
- **Create** `docs/tests/guide-operateur-smoke-6-3-win11-wms.md` -- credited first, then remaining holes only.
- **Create** (optional) `docs/tests/lab-evidence/wms-short-sysex-2026-08-21/README.md` -- durable credit note for mid/bank/long if no journal paths remain.
- `docs/user/unitor-mt4-bridge-win11-wms-user-guide.md` + FR twin -- multi-client ceiling after Win11 SM-7.
- `scripts/lab/sysex-matrix-{mid,bank}-loop.py` + `sysex-long-loopback.py` -- **read-only credit**; do not re-gate.
- `scripts/lab/wms-session-longevity-stress.py` -- optional leftover; not minimum.
- `src/Midi/WmsMidiBackend.*` / `MidiBackendSelect.*` -- **read-only** unless Fail isolates Bridge.
- `_bmad-output/implementation-artifacts/sprint-status.yaml` -- track 6.3 to done after remaining gaps close.

## Tasks & Acceptance

**Execution:**
- [x] `docs/tests/lab-evidence/wms-short-sysex-2026-08-21/README.md` (or equivalent note) -- credit 2026-08-21 WMS mid/bank/long 100% + pointer to midisrv capsule; no re-run.
- [x] `docs/tests/checklists/smoke-mt4-sysex-matrix-mid.md` (+ bank/long peers as applicable) -- stamp Win11 WMS from credited short runs.
- [x] `docs/tests/smoke-epic1-mt4.md` -- stamp Win11 WMS notes/CC from credited/observed lab (re-smoke only if undocumented).
- [x] `docs/tests/guide-operateur-smoke-6-3-win11-wms.md` -- operator pack: credited evidence first, then remaining holes (Matrix-Control GUI, multi-client).
- [x] `docs/tests/checklists/smoke-epic2-matrix-control-mt4.md` -- run Matrix-Control GUI `#1`–`#5` on Win11 WMS; stamp Pass/Fail (`#6` may cite harness; `#7` if time).
- [x] `docs/tests/smoke-epic3-multiclient-mt4.md` -- Live+MIDI-OX on WMS; stamp Win11; rewrite contract from virtualMIDI-only to WMS-aware.
- [x] `docs/user/unitor-mt4-bridge-win11-wms-user-guide.md` + FR twin -- align multi-client / exclusive-mode with Win11 evidence.
- [x] `_bmad-output/implementation-artifacts/sprint-status.yaml` -- done only after remaining-gap ACs land.
- [ ] Optional clock/MTC/longevity Win11 cells -- fill only if run; never invent Pass.

**Acceptance Criteria:**
- Given the 2026-08-21 short WMS harness results, when 6.3 records evidence, then mid/bank/long are credited and **not** re-run as a close gate.
- Given Win11 WMS community claims, when checklists are read, then notes/CC (observed/credited) and Matrix-Control GUI hard vectors show dated Pass/Fail — blank ≠ success.
- Given Live + MIDI-OX on WMS ports, when multi-client is stamped, then smoke contract + Win11 guides describe WMS concurrency honestly (host exclusive ≠ Bridge Fail).
- Given the operator guide, when Monday starts, then it lists credited work first and only the remaining holes to run.

## Spec Change Log

- 2026-08-25 — Closed remaining Win11 WMS holes: Epic 1 notes/CC stamp; Matrix-Control GUI `#1`/`#2`/`#4`/`#5` Pass (`#2` intermittent earlier Fail ×2), `#3` Skip (no MC Master-dump UI), `#6` harness cite; Epic 3 Live+MIDI-OX concurrent Pass with mid-loop Bridge session death documented; Win11 EN+FR multi-client guides WMS-honest (no false “eight” ceiling). Optional clock/MTC/longevity left blank. Robustness / companion UI deferred.

## Verification

**Commands:**
- `python scripts/quality/lint-touched.py` -- expected: exit 0 on any touched scripts/C++ (docs-only OK).

**Manual checks:**
- Credited short-run capsule (or equivalent) exists and links midisrv caveat.
- Harness mid/bank/long Win11 stamps present; Matrix-Control GUI Win11 hard vectors stamped separately.
- `smoke-epic3-multiclient-mt4.md` Win11 filled; contract not virtualMIDI-only.
- Operator guide orders: credit → Matrix-Control GUI → multi-client → optional leftovers.
