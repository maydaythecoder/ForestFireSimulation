#!/bin/bash
xcode-select --install 2>&1 | grep -q "already installed" || sleep 5
SDKROOT=$(xcrun --show-sdk-path 2>/dev/null)
if [ -z "$SDKROOT" ]; then
    g++ -std=c++11 -o forest forestfire.cpp && ./forest "$@"
else
    clang++ -std=c++11 -stdlib=libc++ -I"$SDKROOT/usr/include/c++/v1" -isysroot "$SDKROOT" -o forest forestfire.cpp && ./forest "$@"
fi

