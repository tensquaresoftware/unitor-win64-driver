#!/usr/bin/env bash
# Local quality gate — same commands as the CI quality-gate job.
#
# Usage:
#   bash scripts/quality/run_quality_gate.sh
#   bash scripts/quality/run_quality_gate.sh --base origin/main
#
# Metrics stay on the product lint (C++ and scripts/ Python).
# Comments and machine paths come from the pack copies in this folder.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT=""
BASE=""
ALL=false

usage() {
  cat <<'EOF'
Usage: run_quality_gate.sh [options]

  --root DIR    Project root (default: git toplevel, else cwd)
  --base REF    Diff base (default: origin/main, else main, else HEAD~1)
                Missing base: first-import fallback (comments blocking)
  --all         Full-tree diagnostic for lizard / comments (exit 0 on those)
  -h, --help    Show this help
EOF
}

while [ $# -gt 0 ]; do
  case "$1" in
    --root)
      ROOT="$2"
      shift 2
      ;;
    --base)
      BASE="$2"
      shift 2
      ;;
    --all)
      ALL=true
      shift
      ;;
    -h | --help)
      usage
      exit 0
      ;;
    *)
      echo "Unknown option: $1" >&2
      usage >&2
      exit 2
      ;;
  esac
done

if [ -z "$ROOT" ]; then
  ROOT="$(git rev-parse --show-toplevel 2>/dev/null || pwd)"
fi
ROOT="$(cd "$ROOT" && pwd)"

pick_python() {
  local candidate
  for candidate in python3 python; do
    if command -v "$candidate" >/dev/null 2>&1 && "$candidate" -c "import sys" >/dev/null 2>&1; then
      echo "$candidate"
      return
    fi
  done
  echo "Missing Python interpreter (python3 or python)." >&2
  exit 2
}

PYTHON="$(pick_python)"

LINT_COMMENTS="$SCRIPT_DIR/lint_comments.py"
CHECK_PATHS="$SCRIPT_DIR/check_machine_paths.py"
LINT_PRODUCT="$SCRIPT_DIR/lint-touched.py"

if [ ! -f "$LINT_COMMENTS" ] || [ ! -f "$CHECK_PATHS" ] || [ ! -f "$LINT_PRODUCT" ]; then
  echo "Missing quality gate script next to run_quality_gate.sh" >&2
  exit 2
fi

if ! "$PYTHON" -c "import lizard" 2>/dev/null; then
  echo "Missing dependency: lizard." >&2
  echo "Install with: $PYTHON -m pip install -r scripts/quality/requirements.txt" >&2
  exit 2
fi

if [ -z "$BASE" ]; then
  if git -C "$ROOT" rev-parse --verify origin/main >/dev/null 2>&1; then
    BASE="origin/main"
  elif git -C "$ROOT" rev-parse --verify main >/dev/null 2>&1; then
    BASE="main"
  else
    BASE="HEAD~1"
  fi
fi

FIRST_IMPORT=false
if [ "$ALL" != true ] && ! git -C "$ROOT" rev-parse --verify "$BASE" >/dev/null 2>&1; then
  FIRST_IMPORT=true
fi

echo "== quality gate root: $ROOT =="
echo "== base: $BASE =="
if [ "$FIRST_IMPORT" = true ]; then
  echo "== base not found — first-import fallback (comments blocking, metrics diagnostic) =="
fi

"$PYTHON" "$CHECK_PATHS" --root "$ROOT"

if [ "$ALL" = true ]; then
  "$PYTHON" "$LINT_COMMENTS" --root "$ROOT" --all
  (cd "$ROOT" && "$PYTHON" "$LINT_PRODUCT" --all)
  exit 0
fi

"$PYTHON" "$LINT_COMMENTS" --root "$ROOT" --base "$BASE"
if [ "$FIRST_IMPORT" = true ]; then
  (cd "$ROOT" && "$PYTHON" "$LINT_PRODUCT" --all)
else
  (cd "$ROOT" && "$PYTHON" "$LINT_PRODUCT" --base "$BASE")
fi

echo
echo "Quality gate OK."
