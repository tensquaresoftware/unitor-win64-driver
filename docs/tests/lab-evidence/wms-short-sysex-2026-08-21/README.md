# WMS short SysEx harness credit — durable evidence capsule (2026-08-21)

## Verdict

**Pass (credited short-run):** Matrix mid, Matrix bank burst, and long DIN SysEx each hit **100 %** under **Windows MIDI Services** on Win11 + MT4 on **2026-08-21**.

This capsule records that pipe proof so Story **6.3** does **not** re-run mid / bank / long as a close gate.

## Source of credit

Operator-attested short-run credit from the Intent of:

`_bmad-output/implementation-artifacts/spec-wms-session-longevity-stress.md`

That Intent states short WMS lab runs already hit 100 % on Matrix mid, bank burst, and long DIN SysEx. Ephemeral per-run journals under `tests/lab-logs/` may no longer be present in git; this capsule is the durable stamp.

## What this is (and is not)

| Is | Is not |
|---|---|
| Harness credit for mid / bank / long under **WMS** | Matrix-Control GUI UAT (vectors `#1`–`#5`) |
| Proof the WMS pipe carried those loads once at 100 % | ≥1 h single-session longevity (still open) |
| Input for checklist Win11 WMS stamps on harness checklists | Multi-client Live + MIDI-OX stamp |

## Related caveat — midisrv after Bridge stop

After a clean Bridge WMS stop, MIDI port enumeration can stick until **midisrv** recovery. See:

[`../wms-midisrv-restart-2026-08-21/README.md`](../wms-midisrv-restart-2026-08-21/README.md)

Do not start leftover Win11 lab (longevity, Matrix-Control GUI, multi-client) until elevated midisrv reset + one clean Bridge succeed when enum is dead.

## Checklist stamps

Harness checklists stamped from this credit (2026-08-21 Win11 WMS Pass notes):

- `docs/tests/checklists/smoke-mt4-sysex-matrix-mid.md`
- `docs/tests/checklists/smoke-mt4-sysex-matrix-bank.md`
- `docs/tests/checklists/smoke-mt4-sysex-long-loopback.md`

## Follow-up (not credited here)

- Matrix-Control GUI hard vectors `#1`–`#5` on Win11 WMS
- Live + MIDI-OX multi-client on Win11 WMS
- ≥1 h `wms-session-longevity-stress` (optional leftover; not 6.3 minimum unless renegotiated)
