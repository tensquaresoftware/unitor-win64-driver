# Epic 8 Context: Musician companion for Bridge recovery

<!-- Compiled from planning artifacts. Edit freely. Regenerate with compile-epic-context if planning docs change. -->

## Goal

After this epic, a Windows 11 musician can see at a glance whether the Bridge session is OK, failed, Windows MIDI is stuck, or ports are present, and can trigger rescue from a small app instead of Administrator PowerShell: restart the session, repair Windows MIDI / midisrv (elevation only if Windows requires it), and a USB unplug/replug reminder. The companion is not a substitute for Epic 7 keeping the session alive; Auto-Start alone must not mask an engine failure.

## Stories

- Story 8.1: Companion status and recovery without PowerShell

## Requirements & Constraints

- Target is the Win11 community path on Windows MIDI Services. This epic is a musician-facing recovery surface, not a new MIDI backend.
- Status must distinguish: session OK, session failed, Windows MIDI stuck, ports present.
- Rescue without a terminal: restart the session; repair Windows MIDI / midisrv; show a USB unplug/replug reminder.
- Daily MIDI use stays without Administrator. Elevation is allowed only when Windows requires it to repair midisrv — not as the default recovery path, and not PowerShell Admin as the only path.
- After unplug/replug, usable ports must return without a Windows reboot. Host rescan or a supervised Bridge restart is acceptable and must be honest; reboot-as-recovery is a failure.
- Out of scope: heavy JUCE unless needed; a packaged Python community app; using the companion (or Auto-Start only) to excuse an unfixed session death; rewriting Microsoft MIDI services; custom kernel driver.

## Technical Decisions

- The Bridge remains a user-session process (interactive logon), not a Session-0 Windows service. The companion must not invent a second Auto-Start or session-host model.
- Only a live DeviceSession may create or destroy that unit’s virtual ports, exclusively through MidiBackend. The companion may request restart/recovery; it must not become a second lifecycle owner that creates ports on its own.
- Recovery after a true death or replug is a new session that recreates ports. Do not keep orphan ports alive as a parallel “unavailable” mode.
- Protocol/Profile stay free of Windows MIDI Services and WinUSB headers. The companion observes and rescues the existing WMS Bridge; it does not reimplement cable mapping.
- Windows MIDI / midisrv can remain sick after a Bridge death (stuck service, missing ports). Repairing that Windows state is in scope as a user gesture; rewriting midisrv is not.

## UX & Interaction Patterns

- Small companion app, not a terminal. Clear states at a glance; minimal jargon.
- Recovery actions: restart the Bridge session; repair Windows MIDI / midisrv (prompt elevation only if Windows requires it); remind to unplug/replug USB.
- Supervised restart vs silent session recreate is still an open product question for hot-plug. Whatever the companion shows, it must not fork a second owner of session lifecycle.
- Happy-path Auto-Start (logon / USB arrival) is not the rescue UI. There is no separate UX design contract for V1; keep the surface small.

## Cross-Story Dependencies

- Depends on Epic 7: status must reflect a session that is meant to stay alive. Do not start this epic as a substitute for that engine work.
- Epic 6 already supplies the Win11 Windows MIDI Services backend and the ports the companion reports on.
- This epic has a single story (8.1).
