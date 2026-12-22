#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
set -euo pipefail
cd "$(dirname "$0")/.."
PYTHON="${PYTHON:-python3}"
CC="${CC:-gcc}"
mkdir -p build
"$PYTHON" src/genapi.py
"$PYTHON" src/test_wav.py
"$CC" -mabi=ms -fshort-wchar -c src/check_win.c -o build/check_win.o
"$CC" -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections -O2 src/test_reset.c src/wav.c -o build/test_reset
./build/test_reset
echo 'PASS: editor reset; cancel retains unsaved code; confirm clears state.'
"$PYTHON" src/check_pe.py build
