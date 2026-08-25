# 7.1 WMS session capture — 2026-08-25

## Verdict

Story **7.1 stays open.** Afternoon narrow retest **held** (Next Patch ×5 + short Live + MIDI-OX C3). Morning intermittent deaths are **not** classified: still no `MIDI I/O pump failed` / `session ended unexpectedly` line. Do not change pump kill-vs-survive policy until that line is captured. Observability-only print/flush of first pump failure already landed.

## Morning blocked start (CreatePortSet hang)

- Tee: `tests/lab-logs/wms-preflight-6-3/bridge-matrix-control-20260825T140313.log` (gitignored)
- Hung after Emagic init; never `MIDI I/O running`; forced exit `-1`
- midisrv Status=Running while mido enum hung; `Restart-Service` failed without a true admin window
- Not a pump-fail classification

## Afternoon narrow retest (held)

- Tee: `tests/lab-logs/wms-preflight-6-3/bridge-matrix-control-20260825T142034.log` (gitignored)
- After admin `Stop-Process MidiSrv` + `Start-Service` (new pid); real enum `ok=True elapsed_s=0.11`
- Bridge `--start-session --dev-zadig --midi-backend=wms` reached `MIDI I/O running`
- Matrix-Control Inquiry + **Next Patch ×5** at stock pacing — synth + GUI followed
- Live + MIDI-OX C3 Out 2 → DIN → In 2 held; both hosts saw notes; Out2/In2 LEDs OK
- Log: **no** pump-fail / unexpected-end needles; `send_fail_msgs=0`

## Still open

- Reproduce a death under tee and keep the exact stderr line before any `recordPumpFailure` survive split
- `--auto-session` is not the fix
- Companion UI is Epic 8 (backlog)

## Next lab (when hunting the death)

1. Healthy MIDI enum (not `--recover-only` canned text — use `lab_midi_common.enumerate_midi_ports`)
2. `Set-ExecutionPolicy -Scope Process Bypass` then `.\scripts\lab\start-bridge-wms-tee.ps1`
3. Wait for `MIDI I/O running`; Next Patch and/or C3 loop until death **or** stop
4. On death: do not relaunch; copy `LOG=` + log tail (`MIDI I/O pump failed` / unexpected end)
