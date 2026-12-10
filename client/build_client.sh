#!/bin/bash
set -eu

PROGRAM="client"
BIN_DIR="bin"

CFLAGS="-Wall -Wextra"

SOURCES="
src/main.c
"

echo "Cleaning old executable"

rm -f "$BIN_DIR/$PROGRAM"

echo "Compiling $PROGRAM"

gcc $CFLAGS $SOURCES -o "$BIN_DIR/$PROGRAM"

echo "Build successful"
