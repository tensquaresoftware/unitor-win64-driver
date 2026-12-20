# Windows CI toolchain

Pinned merge gate for the Bridge usermode host (WinUSB + virtualMIDI). Windows x64 only — no macOS/Linux CI runners.

## Workflow

| Item | Value |
|---|---|
| Workflow | `.github/workflows/windows-build.yml` |
| Triggers | `push` to `main`, all `pull_request` |
| Merge gate job | `ci-success` (require this check alone in branch protection) |
| Checkout action | `actions/checkout@v5` |

### Jobs

| Job | Runner | Role |
|---|---|---|
| `quality-gate` | `ubuntu-latest` | `bash scripts/quality/run_quality_gate.sh` on the PR/push diff (product metrics `lint-touched.py` for C++ and `scripts/` Python, comments, machine paths) |
| `build` | `windows-2022` (not `windows-latest`) | After `quality-gate`: CMake configure + Release build; assert `Bridge.exe`; run `BridgeTests` via `ctest` (failure fails the job) |
| `ci-success` | `ubuntu-latest` | Runs with `if: ${{ always() && !cancelled() }}`; the step reads `needs.quality-gate.result` and `needs.build.result` and exits 1 unless both are `success` |

Also: `permissions: contents: read`, and `concurrency` cancels superseded runs on the same PR/branch.

### Build commands (CI)

```text
cmake -S . -B builds/ci -A x64
cmake --build builds/ci --config Release
ctest --test-dir builds/ci -C Release --output-on-failure
```

CMake minimum (project): 3.20. Generator: left to CMake auto-detect on the runner (Visual Studio 2022 on `windows-2022`). Do not hard-pin VS 18 / 2026 generators for V1.

Configure fetches Catch2 (pinned commit `f7cfc885…` / tag `v3.8.0` via FetchContent) for the `BridgeTests` target. Network access on the runner is required for the first configure (or a warm CMake cache).

### Quality gate (CI)

- PR: gate base = `origin/<base_ref>` (fetch base ref first).
- Push to `main`: gate base = `github.event.before` when valid, else `HEAD~1`.
- Command: `bash scripts/quality/run_quality_gate.sh --base …`
- Dependencies: `python3 -m pip install -r scripts/quality/requirements.txt`
- Do **not** use `--all` as a failing CI gate (anti-drift on touched hunks only). Machine paths stay blocking even in `--all`.

### What CI covers (automated)

- Touched-diff quality gate (`quality-gate`: product metrics, comments, machine paths)
- Windows x64 Release build of `Bridge.exe`
- Lean unit tests (`BridgeTests`): synthetic checks of MT4 `DeviceProfile` + `EmagicCableMapper` (+ shared mapper smoke vectors) — **no** live MT4 hardware, WinUSB, virtualMIDI, or DAW

## Local checks

### Windows x64 build + unit tests

```text
cmake --preset debug
cmake --build --preset debug
ctest --test-dir builds/debug -C Debug --output-on-failure
```

Equivalent without presets: `cmake -S . -B builds/debug -A x64` then `cmake --build builds/debug --config Debug`.

Outputs must stay under `builds/` (e.g. `builds/debug`, `builds/ci`). Cursor/VS Code CMake Tools is pinned to preset `debug` via `.vscode/settings.json` so it does not recreate repo-root `build/`.

Finish-of-task on the Windows work PC, from the repo root:

```text
cmake --preset debug
cmake --build --preset debug
ctest --test-dir builds/debug -C Debug --output-on-failure
bash scripts/quality/run_quality_gate.sh
```

Optional CLI smoke (same mapper vectors as unit tests): `Bridge.exe --test-mapper`

### Quality gate (Windows work PC; git + Python + bash)

```text
python -m pip install -r scripts/quality/requirements.txt
bash scripts/quality/run_quality_gate.sh --base origin/main
```

For a PR whose base is not `main`, use the same base ref CI uses (`origin/<base_branch>`).

## Observed versions

The `build` job prints CMake and Visual Studio versions on every green run (`Record toolchain versions` step). Copy the values from a successful Actions log into the table below when first verified on `main` / a PR.

| Tool | Observed on green run | Date |
|---|---|---|
| CMake | _(fill from Actions log)_ | |
| Visual Studio | _(fill from Actions log)_ | |

## What CI does **not** cover (manual Windows PC)

Keep these on a Windows 10/11 x64 machine with hardware / DAW as needed:

- WinUSB bind (Zadig) and live MT4 open
- virtualMIDI port visibility and DAW round-trip
- SysEx, clock, and long soak sessions
- Epic 1 hardware smoke checklist: `docs/tests/smoke-epic1-mt4.md`
- Story **2.5** ~4 h longevity sample (SM-3 / NFR-R1): `docs/tests/checklists/smoke-epic2-longevity-mt4.md` — **lab-only evidence**, not a CI job

## Matrix-Control: reused vs omitted

| Reused (adapted) | Omitted on purpose |
|---|---|
| `quality-gate` + product lint on diff | Multi-OS build matrix (macOS/Linux) |
| `ci-success` as sole merge signal | Draft-PR fast tier / `ci-full` label |
| `actions/checkout@v5` | JUCE checkout / plugin presets |
| Push/PR base resolution for lint | `release.yml` / Authenticode packaging (see [`authenticode-and-smartscreen.md`](authenticode-and-smartscreen.md) — omitted until Guillaume adds a secrets-backed release workflow) |
| Catch2 `BridgeTests` in `build` job | Hardware / DAW automation |
