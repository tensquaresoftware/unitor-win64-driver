---
organization: Ten Square Software
project: unitor-win64-driver
title: Unitor MT4 Bridge — Guide utilisateur Windows 11
author: Guillaume DUPONT
created: 2026-08-21
updated: 2026-12-21
version: "1.3"
product_version: "0.1.0"
---

# Unitor MT4 Bridge — Windows 11

**Unitor MT4 Bridge** permet d’utiliser une interface MIDI **Emagic MT4** sous **Windows 64 bits**. Suite au rachat de la société Emagic par Apple en juillet 2002, aucun pilote officiel n’est disponible pour un fonctionnement sous Windows moderne 64 bits (Windows 10/11). Le dernier pilote Windows fourni par Emagic ne prenait en charge que les systèmes **32 bits** (Windows 98 / 2000 / XP).

Ce projet source-available (Ten Square Software) est un effort **hobby** communautaire : sources publiques sur GitHub, **pas** de certificat de signature payant, et **pas** de promesse que l’installation seule réussit toujours sur un PC tout neuf.

## Ce que couvre cette version

- Dans cette **première version (v1)**, seul le fonctionnement avec la **MT4** est garanti : c’est le modèle testé et documenté par le développeur.
- Dans une future **v2**, la prise en charge des **AMT8**, **Unitor8** et **Unitor8 mk2** pourra suivre — selon l’accueil du projet et la demande des utilisateurs. Ces modèles **ne** sont **pas** promis en v1.

## Deux éditions du Bridge

| Édition | Windows | Comment le MIDI arrive dans votre logiciel | Installation |
|---|---|---|---|
| **Ce guide** | **Windows 11** | **Windows MIDI Services** (intégré) | Relativement simple |
| Autre guide | **Windows 10** | **virtualMIDI** (développé par Tobias Erichsen) — à installer soi-même | Plus technique |

Cette édition Windows 11 est en général la plus simple si votre PC le permet. virtualMIDI **n’est jamais** redistribué avec le Bridge (pour des questions de droits & licence). Le guide Windows 10 explique pourquoi et comment (voir ce guide pour le téléchargement).

Vous souhaitez installer et utiliser le Bridge sous Windows 10 ? Ouvrez le [guide Windows 10](unitor-mt4-bridge-win10-virtualmidi-guide-utilisateur.md). English: [`unitor-mt4-bridge-win11-wms-user-guide.md`](unitor-mt4-bridge-win11-wms-user-guide.md). Choix : [`README.md`](README.md).

## Sommaire

1. [Vérifier les prérequis](#vérifier-les-prérequis)
2. [Installer le Bridge](#installer-le-bridge)
3. [Passer l’avertissement Windows SmartScreen](#passer-lavertissement-windows-smartscreen)
4. [Utiliser le démarrage automatique](#utiliser-le-démarrage-automatique)
5. [Lire les voyants de la MT4](#lire-les-voyants-de-la-mt4)
6. [Faire un premier essai MIDI](#faire-un-premier-essai-midi)
7. [Faire un premier essai SysEx](#faire-un-premier-essai-sysex)
8. [Résoudre les problèmes courants](#résoudre-les-problèmes-courants)
9. [Rétablir le MIDI quand il est coincé](#rétablir-le-midi-quand-il-est-coincé)
10. [Débrancher et rebrancher la MT4](#débrancher-et-rebrancher-la-mt4)
11. [Savoir ce qui marche et ce qui ne marche pas](#savoir-ce-qui-marche-et-ce-qui-ne-marche-pas)
12. [Utiliser deux interfaces MT4](#utiliser-deux-interfaces-mt4)
13. [Lexique](#lexique)

---

# Vérifier les prérequis

| Besoin | Détail |
|---|---|
| Ordinateur | **Windows 11**, **64 bits**, avec **Windows MIDI Services** disponible |
| Matériel | Une interface MIDI **Emagic MT4** |
| Pilote MIDI tiers | **Non requis** dans cette édition — vous **n’installez pas** virtualMIDI |

Si Windows MIDI Services manque, le Bridge **refuse** de faire croire que tout va bien alors qu’aucun port MIDI n’apparaît. Mettez Windows à jour, ou utilisez l’édition Windows 10 si c’est votre machine.

## Logiciels utiles ensuite

Pour les essais du quotidien, ouvrez **votre logiciel de musique habituel** (votre DAW) — par exemple Ableton Live, Cubase, Reaper, Bitwig, etc. Tout éditeur capable d’envoyer et recevoir des notes MIDI, des CC ou même des messages SysEx convient pour un premier essai avec votre home studio.

# Installer le Bridge

Le fichier téléchargé ressemble à : `unitor-mt4-bridge-{version}-win11-wms-setup.exe` (page **Releases** de GitHub — pas un miroir au hasard).

1. Branchez la **MT4** (alimentation + USB) **avant** ou pendant l’installation — l’assistant **ne s’arrête pas** pour vous le demander.
2. Lancez le programme d’installation téléchargé.
3. Acceptez le dossier proposé, en général :

   `C:\Program Files\Ten Square Software\Unitor MT4 Bridge\`

4. Acceptez l’élévation Administrateur **une fois**.
5. Attendez un message de succès clair — ou une installation incomplète si un contrôle a échoué (ce n’est **pas** une install réussie).

L’installation réussit quand Windows 11 + Windows MIDI Services sont disponibles, l’association USB (WinUSB) et le démarrage automatique sont OK. Si, après installation, votre DAW ne propose aucun port `MT4 In` / `MT4 Out`, ce n’est **pas** une installation réussie : le Bridge ou le lien MIDI n’est pas réellement en place. Reprenez le dépannage plutôt que d’ignorer une liste vide.

**Un seul programme d’installation à la fois :** les éditions Windows 11 et Windows 10 partagent la **même identité produit Windows**. En installer une **remplace** l’autre sous Program Files et réécrit le démarrage automatique. Pas d’installation côte à côte des deux éditions.

**WinUSB** est déjà dans Windows. Sur un PC neuf, Windows refuse souvent d’associer tout seul la MT4 à ce pilote, faute de **catalogue de confiance** (*trusted catalog*) signé — ce projet n’en fournit pas.

Si l’étape WinUSB **échoue**, suivez [Associer la MT4 à WinUSB](#associer-la-mt4-à-winusb) — procédure détaillée avec **Zadig**.

# Passer l’avertissement Windows SmartScreen

Windows peut afficher **Microsoft Defender SmartScreen** (« Windows a protégé votre PC »). Cela peut arriver pour un fichier **non signé**, ou signé mais **pas encore** crédité par la réputation. Un avertissement **ne** signifie **pas** automatiquement un malware.

**Ne continuez que si vous avez téléchargé l’installateur depuis les Releases de ce projet.**

Pour vérifier la signature : clic droit → **Propriétés** → **Signatures numériques**. Si l’onglet manque, le fichier est en général **non signé**. Pour ce projet communautaire, le développeur a préféré **ne pas acheter** de certificat Authenticode dont le coût annuel est très élevé.

Quand la politique du PC le permet :

1. Choisissez **Informations complémentaires**.
2. Choisissez **Exécuter quand même**.

Autre piste : clic droit → **Propriétés** → cochez **Débloquer** si affiché, puis Appliquer / OK.

Ne désactivez pas SmartScreen globalement. Sur un PC géré, **Exécuter quand même** peut être bloqué.

# Utiliser le démarrage automatique

Après l’installation, **Unitor MT4 Bridge** se lance tout seul quand vous ouvrez votre session Windows. Ce n’est **pas** un service Windows qui tourne en arrière-plan pour tout le monde : c’est un programme lié **à votre compte utilisateur**.

Une fois connecté (ou après avoir branché la MT4), Windows devrait proposer les ports **`MT4 In 1`**, **`MT4 In 2`**, **`MT4 Out 1`** … **`MT4 Out 4`**. Vous pouvez aussi lancer **Unitor MT4 Bridge** à la main depuis le menu Démarrer. Le même dossier du menu Démarrer contient **Unitor MT4 Companion**, qui montre l’état de la session et permet de rétablir sans terminal. Après connexion, le companion reste une icône près de l’horloge (la fenêtre ne s’ouvre pas tant que vous ne cliquez pas l’icône). Décochez **Start with Windows** dans le companion si vous le voulez seulement depuis le menu Démarrer. Cette case ne coupe pas le démarrage automatique du Bridge.

Pour **désactiver** le démarrage automatique : dans le menu Démarrer, ouvrez le dossier du Bridge et choisissez **Unregister Auto-Start**. Cela **ne** coupe **pas** **Start with Windows** du Companion. Décochez **Start with Windows** dans le companion (ou lancez `Mt4Companion.exe --unregister-logon`) si vous voulez aussi retirer l’icône près de l’horloge.

La désinstallation retire aussi le démarrage automatique, mais seulement pour l’utilisateur Windows qui désinstalle. Sur un autre compte qui avait encore Auto-Start, connectez-vous avec ce compte et choisissez **Unregister Auto-Start** (ou lancez `Bridge.exe --unregister-auto-start`). Idem pour le Companion : la désinstallation retire **Start with Windows** seulement pour l’utilisateur qui désinstalle. Sur un autre compte, décochez **Start with Windows** dans le companion **avant** de désinstaller. Après désinstallation, cet autre compte peut encore essayer de lancer un Companion déjà retiré à la connexion — connectez-vous avec ce compte et désactivez **Unitor MT4 Companion** dans Paramètres → Applications → Démarrage (ou supprimez la valeur `UnitorMt4Companion` dans HKCU Run).

L’association WinUSB peut laisser des restes dans le **Driver Store** après désinstallation jusqu’à ce qu’un administrateur les retire avec `pnputil` — résidu Windows, pas un « fantôme » de ports MIDI du Bridge à lui seul.

# Lire les voyants de la MT4

Sur la face avant de la MT4, les voyants aident à comprendre ce qui se passe :

| Voyant | Couleur | À quoi ça sert (en pratique) |
|---|---|---|
| **MIDI In** | Rouge | Clignote quand la MT4 **reçoit** du MIDI (depuis l’ordinateur ou un appareil branché) |
| **MIDI Out** | Vert | Clignote quand la MT4 **envoie** du MIDI |
| **Patch** | Rouge | Lié au mode Patch de la MT4 (hors usage courant de cette v1 du Bridge) |
| **USB** | Orange | Indique en général que la MT4 est alimentée côté USB et que le lien avec l’ordinateur / le Bridge est actif |

Si le voyant **USB** orange reste éteint alors que le câble est branché, vérifiez l’alimentation, le câble USB, puis que le Bridge tourne. Les voyants **MIDI In** / **MIDI Out** sont utiles pendant vos essais de notes ou de SysEx.

# Faire un premier essai MIDI

| Sens | Noms sous Windows |
|---|---|
| Entrées | `MT4 In 1`, `MT4 In 2` |
| Sorties | `MT4 Out 1` … `MT4 Out 4` |

1. Confirmez l’[installation du Bridge](#installer-le-bridge) et le [démarrage automatique](#utiliser-le-démarrage-automatique) (ou lancez le Bridge une fois).
2. Branchez la MT4.
3. Ouvrez **votre DAW habituel**.
4. Activez au moins **`MT4 In 1`** et **`MT4 Out 1`**.
5. Envoyez des notes (ou des contrôleurs) et vérifiez l’autre sens.

### Réveiller le Computer Mode

La MT4 a un état appelé **Computer Mode** : elle doit « se réveiller » pour bien parler à l’ordinateur. Pour cela, envoyez d’abord un peu de **MIDI ordinaire** — par exemple quelques notes, ou un mouvement de molette / curseur de contrôleur (CC) — depuis votre DAW vers un port **`MT4 Out`**.

Ensuite seulement, lancez un échange SysEx. **Le SysEx seul ne réveille pas** le Computer Mode : si vous commencez directement par un dump, la MT4 peut rester muette.

## Plusieurs applications à la fois

**Ableton Live** et **MIDI-OX** peuvent ouvrir les mêmes ports `MT4 In` / `MT4 Out` en même temps sur ce chemin Windows MIDI Services — vérifié en labo Windows 11 avec des notes concurrentes (par ex. Live Out → boucle DIN → In visible dans MIDI-OX). Le Bridge **n’ajoute pas** de verrou « un seul client ».

Ne partez **pas** d’un plafond fixe « environ huit clients » sous Windows MIDI Services : ce chiffre vient du chemin **Windows 10 / virtualMIDI**. Sous Windows 11, comptez sur ce que votre DAW et Windows MIDI Services acceptent réellement ; **deux** hôtes en même temps est la barre de confort prouvée pour ce guide.

Si un programme refuse d’ouvrir un port déjà pris, ou affiche une erreur du type « exclusive », « exclusive mode » ou « device in use » :

1. C’est en général un réglage **hôte / Windows** — **pas** un Fail de politique Bridge. Désactivez les options MIDI exclusives / takeover dans la DAW si elles existent.
2. Fermez l’autre DAW / éditeur qui tient encore le port, puis rescanner le MIDI.
3. Si le voyant **Patch** de la MT4 est allumé et le voyant **USB** éteint, ou si le MIDI s’arrête dans **toutes** les apps d’un coup : la session Bridge s’est probablement terminée. Suivez [Rétablir le MIDI quand il est coincé](#rétablir-le-midi-quand-il-est-coincé) — **Restart Bridge Session** dans le companion relance la session. Ne relancez pas le Bridge ensuite.

# Faire un premier essai SysEx

1. Bridge en cours ; ports visibles.
2. Envoyez un court message MIDI ordinaire pour le Computer Mode.
3. Dans **votre DAW** ou l’éditeur de votre synthé, sélectionnez les ports et terminez un court échange SysEx (par exemple une sauvegarde / restauration de presets si vous utilisez un éditeur MIDI comme [Matrix-Control](https://github.com/tensquaresoftware/matrix-control), développé par Ten Square Software).

Si vous **débranchez la MT4 au milieu** d’un dump/restauration : rebranchez, rescanner le MIDI, relancez le Bridge si besoin, puis recommencez la session SysEx. Un redémarrage Windows **n’est pas** le correctif normal pour cette interruption.

# Résoudre les problèmes courants

## Windows MIDI Services manquant

Si l’installateur refuse de démarrer, ou si les ports restent vides :

1. Fermez le DAW et quittez **Unitor MT4 Bridge**.
2. **Redémarrez** le PC.
3. Après connexion, ouvrez **Paramètres → Windows Update** et installez les mises à jour en attente.
4. Si Microsoft propose une activation **Windows MIDI Services** / MIDI sur votre build, suivez cette interface — **pas** de PowerShell Admin sur cette édition destinée aux musiciens.
5. Relancez l’installateur Windows 11, ou le Bridge une fois, puis rescanez le MIDI dans le DAW.

PC sous Windows 10 ? Utilisez le [guide Windows 10](unitor-mt4-bridge-win10-virtualmidi-guide-utilisateur.md).

## Associer la MT4 à WinUSB

L’installateur indique qu’il n’a pas pu associer la MT4 à WinUSB ; l’installation est souvent annulée. Sur un PC neuf, Windows refuse souvent le paquet faute de **catalogue de confiance** (*trusted catalog*) — ce projet n’en fournit pas. Dans ce cas, utilisez l’outil gratuit **[Zadig](https://zadig.akeo.ie/)**.

### Avant de commencer

1. Branchez la **MT4** (alimentation + USB).
2. Si possible, débranchez temporairement d’autres périphériques USB peu utiles (clé USB, hub, etc.) pour limiter les lignes dans la liste.
3. Téléchargez Zadig depuis le site officiel ci-dessus (fichier `.exe`, pas d’installation longue).
4. Lancez Zadig. Windows peut demander une confirmation Administrateur — acceptez.

### Étapes dans Zadig

1. Menu **Options** → cochez **List All Devices** (lister tous les périphériques). Sans cette case, la MT4 peut rester invisible.
2. Ouvrez la liste déroulante. La MT4 apparaît souvent comme **Périphérique inconnu** / **Unknown Device** (ou un nom générique) — **ne vous fiez pas** au libellé seul.
3. Regardez la zone **USB ID** sous la liste : choisissez la ligne dont les codes sont **`086A`** (fabricant Emagic) et **`0003`** (produit MT4).
   - C’est le repère fiable en labo. Le texte `MI_02` n’apparaît **pas** toujours dans le nom du périphérique.
   - Si un troisième nombre est affiché (souvent `02`), c’est l’interface USB composite ciblée par le Bridge — en jargon technique : **MI_02** (`USB\VID_086A&PID_0003&MI_02`).
   - **Ne choisissez pas** une autre ligne (souris, clavier, hub, autre périphérique).
4. (Recommandé) Cochez **Edit**, remplacez le nom générique par **`MT4`**, puis validez. Ainsi le Gestionnaire de périphériques affichera « MT4 » au lieu de « inconnu ».
5. À droite de la flèche verte, sélectionnez le pilote cible **WinUSB** (pas libusb-win32 ni libusbK).
6. Cliquez **Install Driver** ou **Replace Driver** (selon le libellé proposé par Zadig).
7. Attendez le message de succès, puis fermez Zadig.

### Ensuite

1. Relancez l’installateur du Bridge s’il avait annulé.
2. Lancez **Unitor MT4 Bridge** (démarrage automatique ou menu Démarrer).
3. Vérifiez que votre DAW propose bien les ports `MT4 In` / `MT4 Out`.

Si plusieurs lignes affichent `086A` / `0003`, arrêtez-vous : une seule interface doit être associée (celle avec le numéro d’interface `02` / **MI_02** s’il est visible).

## Aucun port visible

Reprenez les contrôles simples :

1. Bridge lancé (démarrage automatique ou lancement manuel).
2. MT4 branchée.
3. Windows MIDI Services disponible.
4. Rescan MIDI dans le DAW.

## Pas de réponse SysEx

Envoyez d’abord des notes ou des contrôleurs pour le **Computer Mode**, puis réessayez le SysEx.

# Rétablir le MIDI quand il est coincé

Si le MIDI semble bloqué après un arrêt du Bridge ou une fermeture malpropre, commencez par **Unitor MT4 Companion** dans le menu Démarrer (à côté de **Unitor MT4 Bridge**), ou cliquez son icône près de l’horloge s’il a déjà démarré avec Windows. Une petite fenêtre s’ouvre, et une icône reste près de l’horloge (zone de notification). Fermer la fenêtre la masque là ; clic droit sur l’icône → **Exit** pour quitter. Les libellés (états et boutons) sont en anglais : Bridge session (OK / Failed / Incomplete), Windows MIDI Services (OK / Not responding / Unknown), les entrées et sorties MIDI MT4, MT4 USB, et une ligne **Companion:** pour ce qu’il est en train de faire. **Start with Windows** (cochée par défaut) lance l’icône à la connexion sans ouvrir la fenêtre.

Rétablissez **sans** PowerShell et **sans** terminal Administrateur :

1. Fermez le DAW (et les autres apps MIDI) si vous allez réparer Windows MIDI.
2. Ouvrez **Unitor MT4 Companion**.
3. Utilisez **Restart Bridge Session** pour arrêter le Bridge, puis lancer **une** session Windows MIDI Services.
4. Si Windows MIDI est coincé, utilisez **Repair Windows MIDI Service**. Windows peut demander une autorisation. Si vous refusez, la réparation ne part pas et le companion reste sans droits Administrateur.
5. Si le companion indique que le câble USB de la MT4 n’est **pas vu**, débranchez et rebranchez la MT4, puis faites un rescan MIDI dans le DAW. Ce n’est pas un redémarrage du PC. Tant que le Bridge tourne, le companion traite l’USB comme connecté (il ne peut pas sonder le câble alors). Si vous avez débranché la MT4 pendant que le Bridge tournait encore, utilisez **Restart Bridge Session** — n’attendez pas « not seen ».

**Dernier recours :** redémarrez le PC seulement si le companion n’y arrive pas. Après connexion, ouvrez **Unitor MT4 Companion** et utilisez **Restart Bridge Session** ou **Repair Windows MIDI Service** si besoin (ou laissez le démarrage automatique), puis rouvrez le DAW.

# Débrancher et rebrancher la MT4

1. Débranchez : les ports de cette interface disparaissent.
2. Rebranchez : le Bridge recrée les ports.
3. Au besoin, rescan MIDI, ou **Unitor MT4 Companion** → **Restart Bridge Session**, puis rescan.
4. Quand le câble manque, le companion affiche ce message débranchement / rebranchement + rescan dans la fenêtre.

**OK :** rescan dans le logiciel et/ou redémarrage supervisé du Bridge (y compris **Restart Bridge Session** dans le companion).  
**Pas** le correctif de débranchement : un redémarrage Windows (le reboot reste le dernier recours dans [Rétablir le MIDI quand il est coincé](#rétablir-le-midi-quand-il-est-coincé)).

# Savoir ce qui marche et ce qui ne marche pas

## Ce qui marche dans cette édition Windows 11

- Installation **sans** virtualMIDI
- WinUSB via l’installateur quand Windows accepte le paquet ; sinon Zadig guidé
- 2 entrées / 4 sorties `MT4 In` / `MT4 Out`
- Notes, contrôleurs, horloge / transport, MTC, SysEx
- Démarrage automatique sans Admin quotidien
- Débranchement / rebranchement avec rescan / relance du Bridge
- Nommage pour une **deuxième** MT4 quand vous en avez une (voir plus bas)

## Ce que cette édition ne fait pas

- Succès WinUSB « installateur seul » sur tout PC propre sans étape guidée / **trusted catalog**
- Intégration ou redistribution de virtualMIDI
- Certificat Authenticode payant / SmartScreen silencieux
- Promettre Windows 10 sur cette édition Windows MIDI Services
- Patch mode, LTC/VITC, Fast Mode / AMT, topologies Emagic en cascade
- AMT8 / Unitor8 / Unitor8 mk2 garantis en v1
- Pilote MIDI noyau custom

Notes licence (contributeurs) : [license-and-backends.md](../dev/license-and-backends.md).

# Utiliser deux interfaces MT4

| Interface | Noms de ports |
|---|---|
| Première | `MT4 In N` / `MT4 Out N` |
| Deuxième et suivantes | `MT4 #2 In N` / `MT4 #2 Out N`, etc. |

**À savoir :** ce guide décrit surtout l’usage quotidien d’**une** seule MT4. Les noms de ports pour une deuxième unité existent, mais cela ne signifie pas que le développeur a tout validé en labo avec deux MT4 branchées en même temps. Pour le parcours prouvé, comptez d’abord sur **une** interface.

# Lexique

| Terme | Nom complet | Sens simple |
|---|---|---|
| **MT4** | Emagic MT4 | Interface MIDI à quatre ports ciblée par cette v1 |
| **Bridge** | Unitor MT4 Bridge | Programme Windows qui relie la MT4 à votre DAW |
| **DAW** | Station de travail audio | Votre logiciel de musique habituel (Ableton Live, Cubase, Reaper, Bitwig, …) |
| **Windows MIDI Services** | Pile MIDI Microsoft sous Windows 11 | Façon intégrée de créer les ports `MT4 In` / `MT4 Out` — **sans** installer virtualMIDI |
| **WinUSB** | Pilote USB Windows | Comment Windows parle à la MT4 une fois associée |
| **Zadig** | Outil d’association tiers | Utilisé quand l’installateur ne peut pas associer WinUSB sur un PC propre |
| **SmartScreen** | Microsoft Defender SmartScreen | Avertissement Windows sur les téléchargements peu connus — **Exécuter quand même** uniquement pour les Releases de ce projet |
| **Trusted catalog** | Catalogue de confiance Windows | Absent ici (pas de certificat payant) — Zadig guidé est le contournement hobby |
| **SysEx** | System Exclusive | Messages MIDI pour les sauvegardes / éditeurs de sons |
| **Computer Mode** | Comportement Emagic MT4 | État « prêt pour l’ordinateur » — réveillez-le avec du MIDI ordinaire avant le SysEx |
| **Démarrage automatique** | Auto-Start | Le Bridge se lance avec votre session Windows |
| **virtualMIDI** | Pilote Tobias Erichsen | Uniquement pour l’édition **Windows 10** — pas dans cette édition Windows 11 |
| **MI_02** | Interface USB n°02 | Identifiant technique de la bonne interface composite ; dans Zadig, fiez-vous d’abord à **`086A` / `0003`**, pas au libellé « MI_02 » |

---

Encore un projet mené avec succès via la méthode [BMad](https://github.com/bmad-code-org/bmad-method) !
