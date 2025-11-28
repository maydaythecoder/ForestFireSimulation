#!/bin/bash
# Compile script for Forest Fire Simulation

SDKROOT=$(xcrun --show-sdk-path 2>/dev/null)

if [ -z "$SDKROOT" ]; then
    # Fallback for Linux or if SDK not found
    g++ -std=c++11 -o forest forestfire.cpp "$@"
else
    # macOS with explicit SDK paths
    clang++ -std=c++11 -stdlib=libc++ \
        -I"$SDKROOT/usr/include/c++/v1" \
        -isysroot "$SDKROOT" \
        -o forest forestfire.cpp "$@"
fi

