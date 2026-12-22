/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
ENTRY(entry)
SECTIONS
{
 . = 0x140001000;
 .text : { *(.text .text.*) }
 . = ALIGN(0x1000);
 .rdata : { *(.rodata .rodata.* .data.rel.ro .data.rel.ro.*) }
 . = ALIGN(0x1000);
 .data : { *(.data .data.* .got .got.*) }
 . = ALIGN(0x1000);
 .iat : { *(.iat) }
 . = ALIGN(0x1000);
 .bss : { *(.bss .bss.* COMMON) }
 /DISCARD/ : { *(.note*) *(.comment*) *(.eh_frame*) *(.gnu*) }
}
