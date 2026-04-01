/* * BigOS Public License (BPL) - SDK Header
 * Copyright (c) 2026 BigOS Dev Foundation
 */

#ifndef _BIGOS_H
#define _BIGOS_H

#include <stdint.h>

// تعريف أنواع البيانات الخاصة بنظامنا
typedef uint64_t bsize_t;
typedef int64_t  berror_t;

// أرقام النداءات النظامية (Syscalls) - سيعالجها Bach و Mono
#define SYS_EXIT  0
#define SYS_WRITE 1
#define SYS_READ  2

// هيكل ملفات BELF الذي سيتعرف عليه الـ Loader
typedef struct {
    uint8_t  magic[4];     // "BELF"
    uint32_t version;
    uint64_t elf_size;
    uint64_t sig_offset;
} belf_metadata_t;

#endif

