#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
set -euo pipefail
cd "$(dirname "$0")/.."
export LC_ALL=C
root="$(pwd -P)"
actual="$(git rev-parse --show-toplevel 2>/dev/null || true)"
if [[ "$actual" != "$root" ]]; then
  echo "This folder must be its own Git repository before packaging." >&2; exit 2
fi
if [[ -n "$(git status --porcelain --untracked-files=normal)" ]]; then
  echo "Commit or remove changes first: the archive must match the built source." >&2; exit 2
fi
VERSION="$(cat VERSION)"
if [[ "${GITHUB_REF_TYPE:-}" == tag && "${GITHUB_REF_NAME:-}" != "v${VERSION}" ]]; then
  echo "Tag does not match VERSION (expected v${VERSION})." >&2; exit 2
fi
mkdir -p dist
cp "build/MBqMusicMaster_ISRC_Editor.exe" "dist/MBqMusicMaster_ISRC_Editor_${VERSION}.exe"
cp "build/MBqMusicMaster_ISRC_Editor_Setup.exe" "dist/MBqMusicMaster_ISRC_Editor_Setup_${VERSION}.exe"
cp LICENSE dist/LICENSE.txt
cp docs/Kurzanleitung.pdf dist/
cat > dist/README_RELEASE.txt <<TXT
MBqMusicMaster ISRC Editor ${VERSION}
Marcel und Moritz Blum | Kostenlos | Windows x64
Lizenz: GNU GPLv3 (GPL-3.0-only), siehe LICENSE.txt.

Portable EXE direkt starten oder Setup-EXE für Installation nutzen.
Details siehe Kurzanleitung.pdf. Vor wichtigen Masterdateien eine Kopie testen.
Diese EXEs sind derzeit unsigniert; SHA256.txt enthält Prüfsummen.
Der exakt zugehörige Quellcode liegt in MBqMusicMaster_ISRC_Editor_Source_${VERSION}.zip.
Build aus demselben Commit: siehe BUILD_INFO.txt.
TXT
# Archive all tracked source files from the exact committed revision.
git archive --format=zip --prefix="MBqMusicMaster-ISRC-Editor-${VERSION}/" -o "dist/MBqMusicMaster_ISRC_Editor_Source_${VERSION}.zip" HEAD
(
  cd dist
  sha256sum "MBqMusicMaster_ISRC_Editor_${VERSION}.exe" "MBqMusicMaster_ISRC_Editor_Setup_${VERSION}.exe" "MBqMusicMaster_ISRC_Editor_Source_${VERSION}.zip" > SHA256.txt
)
{
  echo "Source commit: $(git rev-parse HEAD)"
  echo 'Build environment:'
  uname -srm
  "${CC:-gcc}" --version | sed -n '1p'
  "${LD:-ld}" --version | sed -n '1p'
  "${PYTHON:-python3}" --version
  "${PYTHON:-python3}" -c 'from PIL import Image; print("Pillow:", Image.__version__)'
  echo 'Codesigning: not configured; outputs unsigned.'
} > dist/BUILD_INFO.txt
echo "Release files prepared in dist/ (not published)."
