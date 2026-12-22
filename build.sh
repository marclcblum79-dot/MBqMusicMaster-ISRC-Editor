#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
# Build the editor and installer, or build only one stage.
set -euo pipefail
export LC_ALL=C
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/src"
MODE="${1:-all}"
case "$MODE" in all|editor|setup) ;; *) echo "Usage: $0 [all|editor|setup]" >&2; exit 2 ;; esac
CC="${CC:-gcc}"
LD="${LD:-ld}"
PYTHON="${PYTHON:-python3}"
mkdir -p "$ROOT/build"
"$PYTHON" genapi.py
FLAGS=(-mabi=ms -fshort-wchar -fpie -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-builtin -Os -Wall -Wextra -Wno-misleading-indentation -Wno-unused-parameter)
"$CC" "${FLAGS[@]}" -c common.c -o ../build/common.o
"$CC" -c iat.s -o ../build/iat.o
if [[ "$MODE" == all || "$MODE" == editor ]]; then
  "$CC" "${FLAGS[@]}" -c wav.c -o ../build/wav.o
  "$CC" "${FLAGS[@]}" -c editor.c -o ../build/editor.o
  "$LD" --no-relax -T layout.ld -o ../build/editor.elf ../build/editor.o ../build/common.o ../build/wav.o ../build/iat.o
  "$PYTHON" makepe.py ../build/editor.elf ../build/MBqMusicMaster_ISRC_Editor.exe editor
fi
if [[ "$MODE" == all || "$MODE" == setup ]]; then
  # The exact portable EXE is embedded as the installer's payload.
  # A release signer may first sign the portable EXE and then pass that
  # exact, verified file as APP_INPUT when building the installer.
  # The default all-mode always embeds the just-built unsigned executable.
  if [[ "$MODE" == all ]]; then
    export APP_INPUT="$ROOT/build/MBqMusicMaster_ISRC_Editor.exe"
  else
    export APP_INPUT="${APP_INPUT:-$ROOT/build/MBqMusicMaster_ISRC_Editor.exe}"
  fi
  "$PYTHON" - <<'PY'
from pathlib import Path
import os, struct
p=Path(os.environ['APP_INPUT']).read_bytes()
assert p[:2] == b'MZ' and len(p)>256
pe=struct.unpack_from('<I',p,60)[0]
assert p[pe:pe+4]==b'PE\0\0'
assert struct.unpack_from('<H',p,pe+4)[0]==0x8664
Path('payload.h').write_text('static const unsigned char payload[]={\n'+',\n'.join(','.join(str(c) for c in p[i:i+48]) for i in range(0,len(p),48))+'};\n')
PY
  "$CC" "${FLAGS[@]}" -c setup.c -o ../build/setup.o
  "$LD" --no-relax -T layout.ld -o ../build/setup.elf ../build/setup.o ../build/common.o ../build/iat.o
  "$PYTHON" makepe.py ../build/setup.elf ../build/MBqMusicMaster_ISRC_Editor_Setup.exe setup
fi
