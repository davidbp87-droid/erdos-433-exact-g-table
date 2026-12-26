#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o enum enum.c
./enum 5 7 63
python3 verify.py
