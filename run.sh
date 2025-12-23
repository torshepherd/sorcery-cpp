#!/bin/bash

set -euo pipefail

FLAGS="-Wall -Wextra -Werror -Wno-error -Wconversion -Wno-unused -Wno-c23-extensions -std=c++2c"
OPT_FLAGS="-O2"

mkdir -p .cache/build
rm -rf .cache/build/*

./zig c++ -o .cache/build/hello src/hello.cpp $FLAGS
.cache/build/hello