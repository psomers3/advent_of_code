#!/usr/bin/env bash
# Usage: common/new_day.sh <day> [year]
# Scaffolds YEAR/src/day_N.cpp and YEAR/input_files/day_N.txt (year defaults to
# the current one). Creates the year folder and its BUILD.bazel if needed.
set -euo pipefail

day="${1:?usage: common/new_day.sh <day> [year]}"
year="${2:-$(date +%Y)}"
root="$(cd "$(dirname "$0")/.." && pwd)"
dir="$root/$year"

mkdir -p "$dir/src" "$dir/input_files"
if [[ ! -f "$dir/BUILD.bazel" ]]; then
  printf 'load("//common:aoc.bzl", "aoc_year")\n\naoc_year()\n' > "$dir/BUILD.bazel"
  echo "created $year/BUILD.bazel"
fi

src="$dir/src/day_$day.cpp"
if [[ -e "$src" ]]; then
  echo "$year/src/day_$day.cpp already exists" >&2
else
  cp "$root/common/day_template.cpp" "$src"
  echo "created $year/src/day_$day.cpp"
fi

input="$dir/input_files/day_$day.txt"
[[ -e "$input" ]] || { touch "$input"; echo "created $year/input_files/day_$day.txt (paste your input here)"; }

echo "run with: bazel run //$year:day_$day"
