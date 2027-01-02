#!/usr/bin/env bash
# Build and run the tests on this computer, with a pretend strip. Arguments go to GoogleTest, for example:
#   tests/run.sh --gtest_filter='Reveals.*'
set -euo pipefail
cd "$(dirname "$0")/.."
out=tests/.build
# The same ArduinoJson every time, downloaded once.
json=tests/.deps/ArduinoJson.h
json_sum=ab5fbb8268b846b5f4bc5a5fee11bb2c96f7b8b846f5bef6540afb6a9cc76a5b
if ! echo "$json_sum  $json" | sha256sum --check --status 2>/dev/null; then
  mkdir -p tests/.deps
  curl -sfL -o "$json" https://github.com/bblanchon/ArduinoJson/releases/download/v7.4.3/ArduinoJson-v7.4.3.h
  echo "$json_sum  $json" | sha256sum --check --quiet
fi
flags="-std=gnu++2b -Wall -Wno-deprecated-declarations -Wno-reorder -g -fsanitize=address,undefined -fno-sanitize-recover=all"
flags="$flags -DNEO_MAX_PIXELS=65 -Iinclude -Itests/board -isystem tests/.deps ${FLAGS:-}"
mkdir -p "$out"
rm -f "$out"/*.o "$out/tests"
# 4 at a time: fast enough, and safe with little memory. main.cpp is a program for the board.
find src tests -name '*.cpp' ! -path src/main.cpp ! -path 'src/Communication/*' -print0 |
  xargs -0 -P 4 -I{} sh -c 'g++ '"$flags"' -c "$1" -o "'"$out"'/$(basename "$1" .cpp).o"' _ {}
g++ -fsanitize=address,undefined "$out"/*.o -lgtest -lgtest_main -pthread -o "$out/tests"
"$out/tests" --gtest_brief=1 "$@"
