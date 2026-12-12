#!/usr/bin/env bash
# Format all C++ files with clang-format (uses the repo's .clang-format).
#   bazel run //:format             format everything in place
#   bazel run //:format -- --check  list files that need formatting, exit 1 if any
# (or run common/format.sh directly)
set -euo pipefail
# `bazel run` starts us inside the runfiles tree; go back to the real workspace.
cd "${BUILD_WORKSPACE_DIRECTORY:-$(dirname "$0")/..}"
files=$(git ls-files '*.cpp' '*.h')
if [[ "${1:-}" == "--check" ]]; then
  clang-format --dry-run --Werror $files
else
  clang-format -i $files
fi
