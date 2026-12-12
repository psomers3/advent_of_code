#!/usr/bin/env bash
# Format all C++ files with clang-format (uses the repo's .clang-format).
#   common/format.sh          format everything in place
#   common/format.sh --check  list files that need formatting, exit 1 if any
set -euo pipefail
cd "$(dirname "$0")/.."
files=$(git ls-files '*.cpp' '*.h')
if [[ "${1:-}" == "--check" ]]; then
  clang-format --dry-run --Werror $files
else
  clang-format -i $files
fi
