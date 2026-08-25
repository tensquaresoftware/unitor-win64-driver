# Epic 7 Context: WMS session survival for librarian and DAW use

<!-- Compiled from planning artifacts. Edit freely. Regenerate with compile-epic-context if planning docs change. -->

## Goal

After this epic, a Windows 11 studio user can keep one Bridge process alive under Windows MIDI Services through normal Matrix-Control librarian work and a short DAW plus second-client notes loop. The Bridge must not die silently and leave the MT4 stuck in Patch mode with Windows MIDI unresponsive. A remaining failure is dated and honest — never hidden by Auto-Start hot-plug alone. This epic does not reopen Epic 6 packaging and does not ship the musician companion (Epic 8).

## Stories

- Story 7.1: Keep WMS Bridge session alive during librarian and DAW use

## Requirements & Constraints

- Community path is already Win11 + Windows MIDI Services (Epic 6 done). This epic is studio-usable session survival, not a new backend.
- Do not replay 6.3 Validation Matrix smokes (notes/CC, Matrix-Control GUI, multi-client stamps) “to be sure.”
- Do not treat ≥1 h single-session longevity, clock, or MTC as a hard close gate.
- Do not mask a dying session with `--auto-session` as the only fix.
- Out of scope: companion / tray UI; v1.0.0 tag/release; dual-MT4; Authenticode; virtualMIDI MSI embed; Matrix-Control Store sticky and Master-dump UI (other repo); custom kernel driver.
- Pump-error policy (kill session vs log/drop/survive) stays **fail-closed** after 7.1 diagnostic close (2026-08-25 Ask First 3): no captured pump-fail line on a dying session, so no survive split. Recapture that line before changing sites.

## Technical Decisions

- Each MT4 owns one DeviceSession; MIDI bytes stay on the existing mapper / backend seam. Do not rewrite the Emagic cable-mapping core or fold Windows MIDI Services into Protocol/Profile.
- Only a live DeviceSession may create or destroy that unit’s virtual port set, exclusively through MidiBackend APIs. Session teardown destroys ports; recovery after a true death is a new session, not a second lifecycle owner.
- Port names stay session-owned (`MT4 Port N` / `MT4 #K Port N`); backends must not invent ordinal `K`.
- WMS backend, stream assembler, and SendToHost BufferFull retry already shipped — touch them only when lab evidence isolates that path.
- midisrv / Windows MIDI can stay sick after a Bridge death (enum hang, StopPending). Document recovery; do not treat a Microsoft service rewrite as in scope.

## UX & Interaction Patterns

- No companion in this epic. Console and durable logs must make a session death obvious (including the pump-failure line when that path fires).
- Auto-Start remains a user-session Bridge, not a Session-0 service, and must not be the product answer to librarian-normal errors.

## Cross-Story Dependencies

- Depends on Epic 6 complete and a Win11 + MT4 + WMS lab.
- This epic has a single story (7.1): capture the death, decide fail-closed vs survive, apply a minimal Bridge change if agreed, retest Next Patch plus a short multi-client notes loop.
- Epic 8 (companion) stays backlog until 7.1 has a policy and, if fixable, a fix — the companion must not excuse an unfixed session death.
