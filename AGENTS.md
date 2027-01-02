# AGENTS.md — unitor-win64-bridge

Réponds à Guillaume en français. Code, identifiants, chemins, commandes : anglais tels quels.

En cas de litige, `conventions.md` fait foi.

Machine de travail : PC Windows.

## Règles

Lire `.cursor/rules/`.

Produit, déjà là :

- `communication-fr.md`
- `unitor-win64-bridge-project.mdc`
- `cpp-standards.mdc`
- `clean-code.mdc`
- BMad déjà installé : `bmad-agent-chat-titles.mdc`, `bmad-clarity-bar.mdc`, `bmad-story-context-amorce.mdc`

Ajoutées :

- `comments.mdc`
- `clean-code-principles.mdc`
- `solid.mdc`
- `tests.mdc`
- `merge-ready.mdc`
- `branch-pr-flow.mdc`
- `chantier-on-branch.mdc`
- `quality-review.mdc`

Ne pas inventer de règles métier ici. WinUSB, Zadig, pont, installeur restent dans le dépôt. Les tests suivent `conventions.md` §8 et `tests.mdc`.

## Fin de tâche de code

Sur ce PC Windows, depuis la racine :

```bash
cmake --preset debug
cmake --build --preset debug
ctest --test-dir builds/debug -C Debug --output-on-failure
bash scripts/quality/run_quality_gate.sh
```

Si le preset échoue sur le générateur : `cmake -S . -B builds/debug -A x64`, puis `cmake --build builds/debug --config Debug`.

La porte unique est `bash scripts/quality/run_quality_gate.sh`. Elle lance les métriques produit (`scripts/quality/lint-touched.py`, C++ **et** Python de `scripts/`), les commentaires, et les chemins machine. Seuils sur le **diff**, pas Boy Scout du fichier entier.

Si une commande échoue : corriger le finding. Ne pas assouplir les plafonds.

Fin de tâche de code : portes, puis revue courte `quality-review.mdc`. Doc, copy, question : pas cette section.

Le dossier produit est `scripts/`.

## Changelog

Un changement produit visible se date dans `CHANGELOG.md` sous Unreleased.

## Construction

- Presets publics : `CMakePresets.json` (`debug`, `ci`)
- Arbres sous `builds/` seulement
- Pas de chemin machine commité
- Détail Windows : `docs/dev/windows-ci-toolchain.md`

## Licence

La licence du dépôt est `LICENSE` (PolyForm Noncommercial 1.0.0, plus le grant des binaires officiels). Ne pas réintroduire MIT. virtualMIDI et Windows MIDI Services restent des claims séparés.

## Git

Un chantier se fait sur une branche (`chantier-on-branch.mdc`). Commit, push, PR, merge : seulement sur demande explicite.
