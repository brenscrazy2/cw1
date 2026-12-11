#!/bin/sh
set -e

if [ ! -f build/parlaylib/include/parlay/parallel.h ]; then
    git init -q build/parlaylib
    git -C build/parlaylib fetch --depth 1 https://github.com/cmuparlay/parlaylib.git 51017699dcc421f80479cdb238d3092233ad0d26
    git -C build/parlaylib checkout -q --detach FETCH_HEAD
fi
