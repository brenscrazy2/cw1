#!/bin/sh
set -e

cd "$(dirname "$0")"
sh prepare-parlay.sh
clang++ @compile_flags.txt main.cpp parallel.cpp sequential.cpp -o build/cw1
PARLAY_NUM_THREADS=4 ./build/cw1
