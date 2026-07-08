#!/bin/sh
set -e
echo "Building led.c..."
gcc led.c -o led
echo "Build complete: ./led"
