---
organization: Ten Square Software
project: unitor-win64-driver
title: Guide opérateur — Smoke 6.3 Win11 WMS (Validation Matrix)
author: Guillaume DUPONT
created: 2026-08-21
updated: 2026-08-21
---

# Guide opérateur — valider le chemin Win11 + WMS (Story 6.3)

Ce guide te dit **quoi faire lundi**, dans l’ordre, sur le PC **Windows 11** lab avec le Bridge sous **Windows MIDI Services** (WMS) et un **MT4**.

**Règle d’honnêteté :** case vide ≠ Pass. Note **Pass**, **Fail** ou **N/A** + une courte raison.  
**Ne rejoue pas** les harness Matrix mid / bank / long « pour être sûr » : ils sont déjà crédités à 100 % (2026-08-21).

---

## Ce que tu valides (en une phrase)

Le chemin communautaire Win11 + WMS tient la Validation Matrix : notes/CC, SysEx via **Matrix-Control**, et multi-client **Live + MIDI-OX** — sans rejouer le pipe SysEx déjà prouvé au harness.

---

## 1. Déjà crédité (ne pas rejouer)

| Preuve | Verdict | Où c’est écrit |
|---|---|---|
| Matrix mid harness (patch/master ~275 / ~351 B) | **Pass 100 %** — Win11 + WMS + MT4, **2026-08-21** | Capsule [`lab-evidence/wms-short-sysex-2026-08-21/`](lab-evidence/wms-short-sysex-2026-08-21/) · checklist [`checklists/smoke-mt4-sysex-matrix-mid.md`](checklists/smoke-mt4-sysex-matrix-mid.md) |
| Matrix bank harness (~100× patch dumps) | **Pass 100 %** — même lab | Même capsule · [`checklists/smoke-mt4-sysex-matrix-bank.md`](checklists/smoke-mt4-sysex-matrix-bank.md) |
| Long SysEx DIN loopback harness | **Pass 100 %** — même lab | Même capsule · [`checklists/smoke-mt4-sysex-long-loopback.md`](checklists/smoke-mt4-sysex-long-loopback.md) |
| Fragilité **midisrv** après arrêt propre du Bridge | Documenté (enum morte jusqu’à reset) | [`lab-evidence/wms-midisrv-restart-2026-08-21/`](lab-evidence/wms-midisrv-restart-2026-08-21/) |

**Source de crédit courte :** Intent de `_bmad-output/implementation-artifacts/spec-wms-session-longevity-stress.md` (short WMS runs already 100 % on mid / bank / long).

**Important :** harness ≠ UAT **Matrix-Control**. Les vecteurs GUI `#1`–`#5` restent à jouer (section 3).

---

## 2. Avant tout reste de lab (récupération midisrv)

Si, après un stop Bridge WMS, `enumerate_midi_ports` timeout / plus de ports :

1. Ferme DAW / Matrix-Control / MIDI-OX.
2. PowerShell **Administrateur** :

```powershell
Restart-Service midisrv
# if needed:
# Stop-Process -Name midisrv -Force -ErrorAction SilentlyContinue
# Start-Service midisrv
```

3. Relance **une** session Bridge propre (`--start-session --dev-zadig --midi-backend=wms`).
4. Vérifie que les ports `MT4 Input` / `MT4 Output` réapparaissent.

Détail : capsule midisrv ci-dessus. Ne commence pas Matrix-Control ni multi-client sur une enum morte.

---

## 3. Trous restants pour lundi (à jouer)

### 3a — Notes / CC Epic 1 sous Win11 WMS

**État Mac-session (2026-08-21) :** pas de **Pass Win11 WMS daté** trouvé dans [`smoke-epic1-mt4.md`](smoke-epic1-mt4.md) (le vert labo existant est Win10 / virtualMIDI / Boot Camp historique).

**À faire lundi :** smoke notes/CC court sur ≥1 IN + ≥1 OUT via ports WMS (Live ou MIDI-OX). Stamp la preuve dans Epic 1 (date + backend **WMS**). Ne invente pas de Pass depuis le Mac.

### 3b — Matrix-Control GUI `#1`–`#5` (trou SysEx principal)

Ouvre [`checklists/smoke-epic2-matrix-control-mt4.md`](checklists/smoke-epic2-matrix-control-mt4.md). Remplis les lignes **Win11 x64** pour les vecteurs :

| # | Vecteur (résumé) |
|---|---|
| 1 | Device Inquiry round-trip |
| 2 | Single patch dump (~275 B) |
| 3 | Master dump (~351 B) |
| 4 | Edit-buffer / patch push (~275 B) |
| 5 | Live editor stream (7 B / 9 B) |

Optionnel si le temps le permet : `#7` mixed-wire.  
Optionnel `#6` bank : tu **peux** citer le Pass harness bank crédité (2026-08-21) — ce n’est **pas** un substitut pour `#1`–`#5`.

**Attendu :** Pass/Fail daté + backend WMS + ports. Pas de restart Bridge pour un Pass.  
**Interdit :** marquer Pass GUI sans ouvrir Matrix-Control.

### 3c — Multi-client Live + MIDI-OX (SM-7 Win11)

Ouvre [`smoke-epic3-multiclient-mt4.md`](smoke-epic3-multiclient-mt4.md). Colonne **Win11 x64** encore vide.

1. Bridge WMS + MT4, ports visibles.
2. **Ableton Live** + **MIDI-OX** sur les **mêmes** ports WMS en même temps.
3. Notes/CC visibles des deux côtés.
4. Si un hôte refuse en **mode exclusif** → **N/A** (bizarrerie hôte), **pas** Fail Bridge.
5. Stamp Win11 ; plus tard seulement, aligne les guides user Win11 (plafond multi-client) sur cette preuve — **pas** avant.

---

## 4. Hors minimum 6.3 (ne bloque pas lundi)

| Sujet | État |
|---|---|
| ≥1 h `wms-session-longevity-stress` | Ouvert ; laisser vide si non joué |
| Clock / MTC DAW UAT Win11 | Laisser vide si non joué |
| Réécriture guides user multi-client | Après preuve 3c seulement |
| Dual-MT4, Authenticode, virtualMIDI MSI | Hors sujet |

---

## Matériel et logiciels (session lundi)

| Élément | Pourquoi |
|---|---|
| PC **Windows 11 x64** lab | Claim communautaire WMS |
| **MT4** USB + alimentation | Ports physiques |
| Bridge avec `--midi-backend=wms` (+ `--dev-zadig` si bind lab) | Chemin 6.x |
| **Matrix-Control** + Matrix-1000 (DIN Out1↔In1) | Vecteurs GUI `#1`–`#5` |
| **Ableton Live** + **MIDI-OX** | Multi-client |
| Droits admin (une fois) | Reset **midisrv** si enum morte |
| Ce guide + checklists ouverts | Remplir au fil de l’eau |

---

## Ordre recommandé lundi

```text
0) Si enum morte après un stop Bridge → reset midisrv + un Bridge propre
1) Notes/CC Epic 1 court sous WMS → stamp smoke-epic1
2) Matrix-Control GUI #1 → #5 (puis #7 si temps ; #6 cite harness OK)
3) Live + MIDI-OX multi-client → stamp smoke-epic3 Win11
4) (Optionnel) longevity / clock / MTC — seulement si tu as le temps
5) Ne touche PAS aux guides user multi-client tant que 3) n’est pas stampé
```

---

## Ce que tu ne fais pas

- Rejouer mid / bank / long harness « pour compléter »
- Passer la checklist Matrix-Control GUI en Pass sans GUI
- Inventer un Pass notes/CC ou multi-client Win11 depuis le Mac
- Traiter un mode exclusif Live comme Fail Bridge
- Commit sans demande explicite

Bonne session lab.
