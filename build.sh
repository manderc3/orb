#!/bin/sh

if [ ! -d build ]; then
    echo "Build directory missing. Creating."
    mkdir build
fi

cmake -S . -B build
cmake --build build --parallel $(nproc)