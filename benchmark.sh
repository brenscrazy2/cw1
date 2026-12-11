#!/bin/sh
set -e

cd "$(dirname "$0")"
sh prepare-parlay.sh
clang++ @compile_flags.txt benchmark.cpp parallel.cpp sequential.cpp -o build/benchmark
./build/benchmark
