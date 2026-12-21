# Contributing

## Solo developer workflow

- Commits only when explicitly requested
- Commit messages and GitHub issues in English
- Chat with the coding agent in French; generated BMad docs in English — see `conventions.md`
- A visible product change is recorded in `CHANGELOG.md` under Unreleased

## Work machine

Development, Cursor, local build, and unit tests run on a **Windows 10/11 x64** PC. Hardware lab work — WinUSB, DAW, SysEx, installer, Studio-Done measurements — stays on the same Windows family. **Windows 10 x64 is mandatory** in the lab matrix (Win11 alone is not enough). Artifacts go under `builds/`. Windows CI compile is the minimum merge gate; hardware Pass rows stay lab-owned.

Full narrative and pointers: [`docs/dev/contributor-dual-machine-loop.md`](docs/dev/contributor-dual-machine-loop.md).

Related contributor docs (do not duplicate here):

- [`docs/dev/windows-ci-toolchain.md`](docs/dev/windows-ci-toolchain.md)
- [`docs/dev/winusb-bind.md`](docs/dev/winusb-bind.md) — Zadig is contributor fallback only
- [`docs/dev/license-and-backends.md`](docs/dev/license-and-backends.md)

Quality limits stay in `conventions.md` §3 — this file summarizes the loop, not those limits.

## Code quality gate

Mechanical Clean Code limits live in `conventions.md` §3. The single finish-of-task gate is:

```bash
python -m pip install -r scripts/quality/requirements.txt
bash scripts/quality/run_quality_gate.sh
```

Useful variants:

```bash
bash scripts/quality/run_quality_gate.sh --base origin/main
bash scripts/quality/run_quality_gate.sh --all
python scripts/quality/lint-touched.py --all --report-worst 20
python scripts/quality/lint-touched.py --clang-tidy   # when compile_commands.json exists
```

The product metrics lint stays `scripts/quality/lint-touched.py` (C++ **and** `scripts/` Python). Comments and machine paths run from the same gate script.

Definition of done for a coding task: compile (when a target exists) + relevant tests + `run_quality_gate.sh` green on the ticket diff.

Historical debt outside the diff is a separate chore — not a Boy Scout obligation on every ticket.

## Style

Authoritative standards: `conventions.md`. Short C++ rule: `.cursor/rules/cpp-standards.mdc`.
