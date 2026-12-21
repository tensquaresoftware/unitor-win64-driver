---
organization: Ten Square Software
project: unitor-win64-driver
title: Unitor MT4 Bridge — Windows 11 user guide
author: Guillaume DUPONT
created: 2026-08-21
updated: 2026-12-21
version: "1.3"
product_version: "0.1.0"
---

# Unitor MT4 Bridge — Windows 11

**Unitor MT4 Bridge** lets you use an **Emagic MT4** MIDI interface on **Windows 64-bit**. After Apple acquired Emagic in July 2002, no official driver remained for modern 64-bit Windows (Windows 10/11). The last Windows driver Emagic shipped only supported **32-bit** systems (Windows 98 / 2000 / XP).

This source-available project (Ten Square Software) is a community **hobby** effort: public sources on GitHub, **no** paid code-signing certificate, and **no** promise that installation alone always succeeds on every brand-new PC.

## What this version covers

- In this **first version (v1)**, only the **MT4** is guaranteed to work: it is the model the developer has tested and documented.
- In a later **v2**, support for **AMT8**, **Unitor8**, and **Unitor8 mk2** may follow — depending on community interest and user demand. Those models are **not** promised in v1.

## Two editions of the Bridge

| Edition | Windows | How MIDI reaches your software | Installation |
|---|---|---|---|
| **This guide** | **Windows 11** | **Windows MIDI Services** (built in) | Relatively simple |
| Other guide | **Windows 10** | **virtualMIDI** (by Tobias Erichsen) — install it yourself | More technical |

This Windows 11 edition is usually the simplest if your PC supports it. virtualMIDI is **never** redistributed with the Bridge (rights & licence). The Windows 10 guide explains why and how (see that guide for the download).

Want to install and use the Bridge on Windows 10? Open the [Windows 10 guide](unitor-mt4-bridge-win10-virtualmidi-user-guide.md). French: [`unitor-mt4-bridge-win11-wms-guide-utilisateur.md`](unitor-mt4-bridge-win11-wms-guide-utilisateur.md). Choice page: [`README.md`](README.md).

## Contents

1. [Check the prerequisites](#check-the-prerequisites)
2. [Install the Bridge](#install-the-bridge)
3. [Pass the Windows SmartScreen warning](#pass-the-windows-smartscreen-warning)
4. [Use automatic start](#use-automatic-start)
5. [Read the MT4 front-panel lights](#read-the-mt4-front-panel-lights)
6. [Try your first MIDI notes](#try-your-first-midi-notes)
7. [Try your first SysEx transfer](#try-your-first-sysex-transfer)
8. [Fix common problems](#fix-common-problems)
9. [Recover when MIDI is stuck](#recover-when-midi-is-stuck)
10. [Unplug and replug the MT4](#unplug-and-replug-the-mt4)
11. [Know what works and what does not](#know-what-works-and-what-does-not)
12. [Use two MT4 interfaces](#use-two-mt4-interfaces)
13. [Glossary](#glossary)

---

# Check the prerequisites

| Need | Detail |
|---|---|
| Computer | **Windows 11**, **64-bit**, with **Windows MIDI Services** available |
| Hardware | An **Emagic MT4** MIDI interface |
| Extra MIDI driver | **Not required** in this edition — you do **not** install virtualMIDI |

If Windows MIDI Services is missing, the Bridge **refuses** to pretend everything is fine when no MIDI ports appear. Update Windows, or use the Windows 10 edition if that is your machine.

## Software you may use later

For everyday checks, open **your usual music software** (your DAW) — for example Ableton Live, Cubase, Reaper, Bitwig, etc. Any editor that can send and receive MIDI notes, controllers (CC), or even SysEx is fine for a first try in your home studio.

# Install the Bridge

Download name looks like: `unitor-mt4-bridge-{version}-win11-wms-setup.exe` (from this project’s GitHub **Releases** page — not a random mirror).

1. Plug in the **MT4** (power + USB) **before** or while running the installer — the wizard does **not** pause to ask you to plug it in.
2. Run the installer you downloaded.
3. Accept the suggested folder, usually:

   `C:\Program Files\Ten Square Software\Unitor MT4 Bridge\`

4. Allow the Administrator prompt **once** (Program Files and USB association).
5. Wait for a clear success message — or an incomplete install if a check failed (that is **not** a successful install).

Install succeeds when Windows 11 with Windows MIDI Services is available, USB association (WinUSB) is OK, and automatic start is registered for your Windows user account. If after install your DAW shows no `MT4 In` / `MT4 Out` ports, that is **not** a successful install: the Bridge or the MIDI link is not really in place. Fix the problem instead of treating an empty port list as OK.

**One installer at a time:** the Windows 11 and Windows 10 installers share the **same Windows product identity**. Installing one **replaces** the other under Program Files and rewires automatic start to that edition. Do not expect both editions side-by-side on one PC.

**WinUSB** is already in Windows. On a brand-new PC, Windows often refuses to associate the MT4 with that driver on its own, because there is no signed **trusted catalog** — this project does not provide one.

If the installer’s WinUSB step **succeeds**, you are done for USB. If that step **fails** (common on a clean PC), follow [Associate the MT4 with WinUSB](#associate-the-mt4-with-winusb) — detailed **Zadig** steps.

# Pass the Windows SmartScreen warning

Windows may show **Microsoft Defender SmartScreen** (“Windows protected your PC”). That can happen when a file is **unsigned**, or signed but **not yet trusted by reputation**. A warning does **not** automatically mean malware.

**Only continue if you downloaded the installer from this project’s Releases.**

To check whether **this** file is signed: right-click → **Properties** → **Digital Signatures**. If that tab is missing, the file is typically **unsigned**. For this community project, the developer chose **not to buy** an Authenticode certificate, whose yearly cost is very high.

When your PC’s policy allows it:

1. Choose **More info**.
2. Choose **Run anyway**.

Alternate: right-click the installer → **Properties** → enable **Unblock** if shown, then Apply / OK, and run it again.

Do **not** turn SmartScreen off globally or run copies from untrusted mirrors. On managed PCs, policy may block **Run anyway** — try a personal machine or ask your admin.

# Use automatic start

After installation, **Unitor MT4 Bridge** starts on its own when you sign in to Windows. It is **not** a Windows service running in the background for every account: it is a program tied to **your user session**.

Once you are signed in (or after you plug in the MT4), Windows should show ports **`MT4 In 1`**, **`MT4 In 2`**, **`MT4 Out 1`** … **`MT4 Out 4`**. You can also start **Unitor MT4 Bridge** by hand from the Start menu. The same Start menu folder includes **Unitor MT4 Companion**, which shows whether the session is OK and lets you recover without a terminal. After sign-in, the companion sits as an icon next to the clock (the window stays hidden until you click the icon). Uncheck **Start with Windows** in the companion if you only want it from the Start menu. That checkbox does not turn the Bridge Auto-Start on or off.

To **turn off** automatic start: open the Bridge folder in the Start menu and choose **Unregister Auto-Start**. That does **not** stop Companion **Start with Windows**. Uncheck **Start with Windows** in Companion (or run `Mt4Companion.exe --unregister-logon`) if you want the clock icon gone too.

Uninstalling also removes automatic start, but only for the Windows user who runs the uninstall. On another Windows account that still had Auto-Start, sign in as that user and choose **Unregister Auto-Start** (or run `Bridge.exe --unregister-auto-start`) before you expect logon to stay quiet. The same is true for Companion: uninstall clears **Start with Windows** only for the user who uninstalls. On another account, uncheck **Start with Windows** in Companion **before** uninstall. After uninstall, that other account can still try to launch a removed Companion at sign-in — sign in as that user and turn off **Unitor MT4 Companion** under Settings → Apps → Startup (or delete the `UnitorMt4Companion` value in HKCU Run).

WinUSB association may leave **Driver Store** leftovers after uninstall until an administrator removes them with `pnputil` — that is a Windows residual, not a Bridge “ghost” MIDI port by itself.

# Read the MT4 front-panel lights

On the front of the MT4, the lights help you see what is going on:

| Light | Colour | What it means in practice |
|---|---|---|
| **MIDI In** | Red | Blinks when the MT4 **receives** MIDI (from the computer or a plugged-in device) |
| **MIDI Out** | Green | Blinks when the MT4 **sends** MIDI |
| **Patch** | Red | Related to the MT4 Patch mode (outside everyday use of this v1 Bridge) |
| **USB** | Orange | Usually means the MT4 is powered over USB and the link with the computer / Bridge is active |

If the orange **USB** light stays off while the cable is plugged in, check power, the USB cable, then that the Bridge is running. The **MIDI In** / **MIDI Out** lights are useful during your note or SysEx tests.

# Try your first MIDI notes

| Direction | Names in Windows |
|---|---|
| Inputs | `MT4 In 1`, `MT4 In 2` |
| Outputs | `MT4 Out 1` … `MT4 Out 4` |

1. Confirm [Install the Bridge](#install-the-bridge) and [Use automatic start](#use-automatic-start) (or launch **Unitor MT4 Bridge** once).
2. Plug in the MT4.
3. Open **your usual DAW**.
4. Enable at least **`MT4 In 1`** and **`MT4 Out 1`**.
5. Send notes (or controllers) and check the other direction.

### Wake Computer Mode

The MT4 has a state called **Computer Mode**: it must “wake up” before it talks cleanly to the computer. To wake it, first send some **ordinary MIDI** — for example a few notes, or a short controller (CC) move — from your DAW to an **`MT4 Out`** port.

Only then start a SysEx exchange. **SysEx alone does not wake** Computer Mode: if you begin with a dump right away, the MT4 may stay silent.

## Use several applications at once

**Ableton Live** and **MIDI-OX** can open the same `MT4 In` / `MT4 Out` ports together on this Windows MIDI Services path — lab-checked on Windows 11 with concurrent notes (for example Live Out → DIN loopback → In visible in MIDI-OX). The Bridge does **not** add its own “one client only” lock.

Do **not** assume a fixed “about eight clients” ceiling on Windows MIDI Services: that figure comes from the **Windows 10 / virtualMIDI** path. On Windows 11, use what your DAW and Windows MIDI Services actually allow; two hosts at once is the proven comfort bar for this guide.

If a program refuses to open a port that is already in use, or shows an error such as “exclusive”, “exclusive mode”, or “device in use”:

1. That is usually a **host / Windows** setting — **not** a Bridge policy Fail. Turn off exclusive / takeover MIDI options in the DAW if present.
2. Close the other DAW / editor that still holds the port, then rescan MIDI.
3. If the MT4 **Patch** light is on and the **USB** light is off, or MIDI stops in every app at once: the Bridge session likely ended. Use [Recover when MIDI is stuck](#recover-when-midi-is-stuck) — **Restart Bridge Session** in Companion starts the session for you. Do not launch Bridge again after that restart.

# Try your first SysEx transfer

1. Bridge running; `MT4 In` / `MT4 Out` visible.
2. Send a short ordinary MIDI message for Computer Mode.
3. In **your usual DAW** or synthesizer editor, select the matching ports and complete a short SysEx exchange (for example a patch dump / restore if you use a MIDI editor such as [Matrix-Control](https://github.com/tensquaresoftware/matrix-control), by Ten Square Software).

If you **unplug the MT4 in the middle** of a dump/restore: plug it back in, rescan MIDI, relaunch the Bridge if needed, then restart the SysEx session. A Windows reboot is **not** the normal recovery for that interruption.

# Fix common problems

## Windows MIDI Services is missing

If the installer refuses to start, or ports stay empty after what looked like a good day:

1. Close your DAW and quit **Unitor MT4 Bridge**.
2. **Reboot** the PC.
3. After sign-in, open **Settings → Windows Update** and install pending updates (Windows MIDI Services often arrives with OS updates).
4. If Microsoft shows an optional **Windows MIDI Services** / MIDI enablement step on your build, follow that screen — **no** PowerShell Admin is required for this musician edition.
5. Run the Windows 11 installer again, or launch the Bridge once and rescan MIDI in the DAW.

Still on Windows 10 hardware? Use the [Windows 10 guide](unitor-mt4-bridge-win10-virtualmidi-user-guide.md) instead.

## Associate the MT4 with WinUSB

The installer reports that it could not associate the MT4 with WinUSB; install is often rolled back. On a brand-new PC, Windows often refuses the package for lack of a **trusted catalog** — this project does not provide one. In that case, use the free tool **[Zadig](https://zadig.akeo.ie/)**.

### Before you start

1. Plug in the **MT4** (power + USB).
2. If practical, temporarily unplug other unused USB devices so the list stays shorter.
3. Download Zadig from the official site above (a single `.exe`).
4. Launch Zadig. Windows may ask for Administrator confirmation — accept.

### Steps in Zadig

1. Open the **Options** menu and enable **List All Devices**. Without this, the MT4 may not appear.
2. Open the device drop-down. The MT4 often shows as **Unknown Device** (or another generic label) — **do not** trust the name alone.
3. Look at the **USB ID** area under the list: pick the line whose codes are **`086A`** (Emagic vendor) and **`0003`** (MT4 product).
   - That is the reliable lab cue. The text `MI_02` does **not** always appear in the device name.
   - If a third number is shown (often `02`), that is the composite USB interface the Bridge targets — technical jargon: **MI_02** (`USB\VID_086A&PID_0003&MI_02`).
   - **Do not** pick another line (mouse, keyboard, hub, other device).
4. (Recommended) Tick **Edit**, replace the generic name with **`MT4`**, then confirm. Device Manager will then show “MT4” instead of “Unknown”.
5. To the right of the green arrow, choose target driver **WinUSB** (not libusb-win32 or libusbK).
6. Click **Install Driver** or **Replace Driver** (whichever label Zadig shows).
7. Wait for the success message, then close Zadig.

### Afterwards

1. Re-run the Bridge installer if it rolled back.
2. Launch **Unitor MT4 Bridge** (automatic start or Start menu).
3. Confirm your DAW lists `MT4 In` / `MT4 Out` ports.

If several lines show `086A` / `0003`, stop: associate only one interface (the one with interface number `02` / **MI_02** if visible).

## No ports visible

Use the same simple checks:

1. Bridge running (automatic start or manual launch).
2. MT4 plugged in.
3. Windows MIDI Services available.
4. MIDI device rescan in your DAW.

## No SysEx reply

Send controllers or notes first for **Computer Mode**, then retry SysEx.

# Recover when MIDI is stuck

If MIDI looks stuck after you stop the Bridge or after a messy quit, start with **Unitor MT4 Companion** from the Start menu (next to **Unitor MT4 Bridge**), or click its icon next to the clock if it already started with Windows. It opens a small window and sits as an icon next to the clock (notification area). Closing the window hides it there; right-click the icon → **Exit** to quit. The window shows Bridge session (OK / Failed / Incomplete), Windows MIDI Services (OK / Not responding / Unknown), MT4 MIDI inputs and outputs, MT4 USB, and a **Companion:** line for what it is doing. **Start with Windows** (checked by default) launches the icon at sign-in without opening the window.

Recover **without** PowerShell and **without** an Administrator terminal:

1. Close your DAW (and other MIDI apps) if you are about to repair Windows MIDI.
2. Open **Unitor MT4 Companion**.
3. Use **Restart Bridge Session** to stop the Bridge, then start **one** Windows MIDI Services session.
4. If Windows MIDI is stuck, use **Repair Windows MIDI Service**. Windows may ask for permission. If you cancel, repair does not run and the companion stays without Administrator rights.
5. If the companion says the MT4 USB cable is **not seen**, unplug and replug the MT4, then rescan MIDI in your DAW. That is not a reboot. While the Bridge is running, the companion treats USB as connected (it cannot probe the cable then). If you unplugged the MT4 while the Bridge was still up, use **Restart Bridge Session** — do not wait for “not seen”.

**Last resort:** reboot the PC only if the companion cannot recover. After sign-in, open **Unitor MT4 Companion** and use **Restart Bridge Session** or **Repair Windows MIDI Service** if needed (or rely on automatic start), then open the DAW.

# Unplug and replug the MT4

1. Unplug: that interface’s ports disappear.
2. Plug back in: the Bridge recreates the ports.
3. If needed, rescan MIDI in your software, or use **Unitor MT4 Companion** → **Restart Bridge Session**, then rescan.
4. When the cable is missing, the companion shows that unplug/replug + DAW rescan message in the window.

**OK recovery:** host MIDI rescan and/or a supervised Bridge restart (including **Restart Bridge Session** in the companion).  
**Not the unplug/replug fix:** a full Windows reboot (reboot stays last-resort in [Recover when MIDI is stuck](#recover-when-midi-is-stuck)).

# Know what works and what does not

## What works in this Windows 11 edition

- Install **without** virtualMIDI
- WinUSB via the installer when Windows accepts the package; otherwise guided Zadig
- 2 inputs / 4 outputs as `MT4 In` / `MT4 Out`
- Notes, controllers, clock / transport, MTC, SysEx at editor scale
- Automatic start without daily Administrator
- Unplug/replug with rescan / Bridge relaunch
- Second MT4 naming when you have one (see below)

## What this edition does not do

- Installer-alone WinUSB success on every clean PC without guided steps / **trusted catalog**
- Embedding or shipping virtualMIDI
- A paid Authenticode certificate / silent SmartScreen
- Promising Windows 10 on this Windows MIDI Services edition (use the Windows 10 guide)
- Patch mode, LTC/VITC, Fast Mode / AMT features, cascaded Emagic topologies
- Guaranteed AMT8 / Unitor8 / Unitor8 mk2 in v1
- A custom kernel MIDI driver

Deeper licence notes for contributors: [license-and-backends.md](../dev/license-and-backends.md).

# Use two MT4 interfaces

| Interface | Port names |
|---|---|
| First | `MT4 In N` / `MT4 Out N` |
| Second and later | `MT4 #2 In N` / `MT4 #2 Out N`, and so on |

**Note:** this guide mainly covers daily use of **one** MT4. Port names for a second unit exist, but that does **not** mean the developer fully validated two MT4s plugged in at once in the lab. For the proven path, start with a **single** interface.

# Glossary

| Term | Full name | Plain meaning |
|---|---|---|
| **MT4** | Emagic MT4 | Four-port MIDI interface this v1 Bridge targets |
| **Bridge** | Unitor MT4 Bridge | The Windows program that connects the MT4 to your DAW |
| **DAW** | Digital Audio Workstation | Your usual music software (Ableton Live, Cubase, Reaper, Bitwig, …) |
| **Windows MIDI Services** | Microsoft MIDI stack on Windows 11 | Built-in way this edition creates the `MT4 In` / `MT4 Out` ports — **no** virtualMIDI install |
| **WinUSB** | Windows USB user-mode driver | How Windows talks to the MT4 over USB once associated |
| **Zadig** | Third-party association helper | Tool used when the installer cannot associate WinUSB on a clean PC |
| **SmartScreen** | Microsoft Defender SmartScreen | Windows warning on unsigned or little-known downloads — use **Run anyway** only for this project’s Releases |
| **Trusted catalog** | Signed driver catalog Windows trusts | Missing here (no paid certificate) — guided Zadig is the hobby workaround |
| **SysEx** | System Exclusive | MIDI messages used for synth dumps / editor sessions |
| **Computer Mode** | Emagic MT4 behaviour | MT4 “awake for computer” state — wake it with ordinary MIDI before SysEx |
| **Automatic start** | Auto-Start | Bridge launches with your Windows user session |
| **virtualMIDI** | Tobias Erichsen driver | Used on the **Windows 10** edition only — not part of this Windows 11 edition |
| **MI_02** | USB interface #02 | Technical id for the correct composite interface; in Zadig, trust **`086A` / `0003` first**, not a “MI_02” label |

---

Yet another project successfully completed with [BMad](https://github.com/bmad-code-org/bmad-method)!
