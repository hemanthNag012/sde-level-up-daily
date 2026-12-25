#!/usr/bin/env bash
# Compiles every solution with its test and runs it. Used locally and in CI.
set -euo pipefail
cd "$(dirname "$0")"
out=$(mktemp -d)
pass=0
for t in *.test.cpp; do
  g++ -std=c++17 -O2 -Wall -Wextra -Werror -Wno-misleading-indentation -o "$out/${t%.cpp}" "$t"
  "$out/${t%.cpp}"
  echo "ok   ${t%.test.cpp}"
  pass=$((pass+1))
done
echo "$pass solutions passed"
