/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#ifndef MBQ_WAV_H
#define MBQ_WAV_H
#include <stdint.h>
#include <stddef.h>
#define XML_MAX (1024*1024)
typedef int (*ReadAt)(void*,uint64_t,void*,uint32_t);
typedef int (*Write)(void*,const void*,uint32_t);
typedef struct {
 void *ctx; ReadAt read; uint64_t size, axoff, axnext, data;
 uint32_t axlen, rate, samples; uint16_t channels,bits,format;
 char old_code[64]; int has_code; uint32_t xml_from,xml_to,insert_at;
 int has_ax, writable;
} Wave;
int normalize(const char*,char out[13]);
int wave_read(Wave*,void*,ReadAt,uint64_t,unsigned char*);
int wave_write(Wave*,const unsigned char*,const char*,Write,void*,unsigned char*,uint32_t);
#endif
