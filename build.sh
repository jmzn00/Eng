#!/usr/bin/env bash
set -e

cmake -S . -B build-local -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

if [[ ! -e compile_commands.json && ! -L compile_commands.json ]]; then
  ln -s build-local/compile_commands.json compile_commands.json
fi

cmake --build build-local --target Eng
