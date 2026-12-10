#!/bin/bash
set -eu

PROGRAM="echo-server"
BIN_DIR="bin"

CFLAGS="-Wall -Wextra"
INCLUDES="-Isrc/include"

SOURCES="
src/main.c
src/service/net.c
"

echo "Cleaning old executable"
rm -f "$BIN_DIR/$PROGRAM"

echo "Compiling $PROGRAM"

gcc $CFLAGS $INCLUDES $SOURCES -o "$BIN_DIR/$PROGRAM"

echo "Build successful"
