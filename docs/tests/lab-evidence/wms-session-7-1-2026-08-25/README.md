# 7.1 WMS session capture — 2026-08-25

Times below are **CEST (UTC+2)** unless a log header says `started_utc`.

## Verdict

Story **7.1 recorded as dated diagnostic** (operator Ask First **3**, 2026-08-25 14:45 CEST). Fail-closed pump policy **unchanged**. No invented Pass for the **6.3 mid-session** deaths (Next Patch Fail ×2 / C3 loop) or for this day's morning **pre-pump hang**.

After a healthy MidiSrv (real `enumerate_midi_ports` ~0.1 s), librarian Next Patch and a short notes loop **held** on two live tees. The morning 7.1 tee hung after Emagic init and never reached `MIDI I/O running` — that is not the 6.3 mid-session death, and it still has **no** `MIDI I/O pump failed` / `session ended unexpectedly` line, so there is no evidence to switch kill-vs-survive sites. Observability-only print/flush of the first pump failure already landed in `5590ea4` (stop latch first, then print). If a later death hits the pump path, the tee should keep `MIDI I/O pump failed: …` then the CLI `(K=…)` line. A hang **before** the pump (no `MIDI I/O running`) still will not print that line.

`--auto-session` is not the fix. Companion UI remains Epic 8.

## Morning blocked start (hung after Emagic init)

- Tee: `tests/lab-logs/wms-preflight-6-3/bridge-matrix-control-20260825T140313.log` (gitignored; local stamp 14:03 CEST)
- Hung after Emagic init; never `MIDI I/O running`; forced exit `-1`
- No CreatePortSet / pump-fail line in that log — do not treat the hang as a classified pump site
- midisrv Status=Running while mido enum hung; `Restart-Service` failed without a true admin window
- Not a pump-fail classification

## Afternoon narrow retest (held)

- Tee: `tests/lab-logs/wms-preflight-6-3/bridge-matrix-control-20260825T142034.log` (gitignored; ~14:20 CEST)
- After admin `Stop-Process MidiSrv` + `Start-Service` (new pid); real enum `ok=True elapsed_s=0.11`
- Bridge `--start-session --dev-zadig --midi-backend=wms` reached `MIDI I/O running`
- Matrix-Control Inquiry + **Next Patch ×5** at stock pacing — synth + GUI followed
- Live + MIDI-OX C3 Out 2 → DIN → In 2 held; both hosts saw notes; Out2/In2 LEDs OK
- Log: **no** pump-fail / unexpected-end needles; `send_fail_msgs=0`

## Late-afternoon hunt (held — diagnostic close)

- Tee: `tests/lab-logs/wms-preflight-6-3/bridge-matrix-control-20260825T143934.log` (gitignored; 14:39 CEST)
- Enum before reset: TimeoutExpired 20 s (Status=Running ≠ healthy). One elevated MidiSrv reset: pid 18404 → 15268. Re-enum `ok=True elapsed_s=0.125`
- One Bridge tee; `MIDI I/O running`; auto C3 notes Out2→In2 (~1700 note-on sent / ~3398 note-on+note-off recv, ~5.7 min)
- Operator: Matrix-Control ×3 launches, 5–7 Next Patch each, different banks and start patches; app close/relaunch OK
- Counters at operator stop: `send_fail_msgs=0` `inquiry_out=9` `identity_reply_in=9`; **no** pump-fail / unexpected-end line
- Operator stop of Bridge: log footer `Bridge exited code=-1` (same code as a crashy stop — not a captured pump death)

## Plan if death returns

1. Confirm MIDI enum is healthy (`enumerate_midi_ports`, ~0.1 s). If not: **one** MidiSrv reset, **one** Bridge tee.
2. `scripts/lab/start-bridge-wms-tee.ps1`; wait for `MIDI I/O running`.
3. Next Patch and/or notes until death. Do not relaunch Bridge in a loop.
4. Keep the exact stderr line (`MIDI I/O pump failed: …` and/or CLI `(K=…)` / `session ended unexpectedly`). Then Ask First before any survive split.
5. Reopen work from this evidence (same 7.1 policy question) — do not treat `--auto-session` as the fix.

## Still open (out of this diagnostic close)

- Recapture a real **pump-path** death under tee before any `recordPumpFailure` survive split
- midisrv sticky recovery remains admin / UAC (Epic 8 companion)

Standing constraint (not leftover work): `--auto-session` is not the product success path.
