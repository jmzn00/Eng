#!/usr/bin/env bash
set -e

cmake -S . -B build-local -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build-local --target Editor
