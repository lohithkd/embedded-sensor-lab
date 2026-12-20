#!/bin/sh
set -eu
cd "$(dirname "$0")"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
for src in battery/battery.ino obstacle/obstacle.ino tests.cpp; do
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Werror -pedantic -x c++ "$src" -o "$out/run"
    "$out/run"
done
