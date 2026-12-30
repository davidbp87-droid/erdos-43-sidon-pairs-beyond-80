#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
gcc -O2 -o verify2 verify2.c
./verify2
echo "run_tests: PASS"
