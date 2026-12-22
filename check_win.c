/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#include "win.h"
_Static_assert(sizeof(void*)==8,"x64");
_Static_assert(sizeof(wchar_t)==2,"UTF-16 wchar");
_Static_assert(sizeof(WNDCLASSEXW)==80,"WNDCLASSEXW");
_Static_assert(sizeof(MSG)==48,"MSG");
_Static_assert(sizeof(PAINTSTRUCT)==72,"PAINTSTRUCT");
_Static_assert(sizeof(OPENFILENAMEW)==152,"OPENFILENAMEW");
_Static_assert(sizeof(GUID)==16,"GUID");

_Static_assert(sizeof(DRAWITEMSTRUCT)==64,"DRAWITEMSTRUCT");
