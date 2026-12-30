// SPDX-License-Identifier: MIT
#ifndef EFI64DOS_EDOS_H
#define EFI64DOS_EDOS_H
#include <stdint.h>
#define EDOS_MAGIC 0x534F4445U
#define EDOS_VERSION 1
#define EDOS_FLAG_PIE       (1 << 0)
#define EDOS_FLAG_NEEDS_FPU (1 << 1)
#define EDOS_FLAG_CONSOLE   (1 << 2)
#define EDOS_FLAG_OS_API    (1 << 3) /* R8 supplies OsApi to Newlib _start */
#define EDOS_FLAG_SPLIT (1 << 4) /* reserved holds page-aligned end of RX */
#define EDOS_FLAG_DYNAMIC (1 << 5)
#define EDOS_FLAG_DRIVER (1 << 7)
#define EDOS_FLAG_LIBRARY (1 << 6)
#define EDOS_DYN_MAGIC 0x314c4445u /* EDL1, follows DIR64 sites */
#define EDOS_IMPORT_ADDR64 1
#define EDOS_IMPORT_PC32 2
/* Keep the executable and its imports within signed PC32 reach. */
#define EDOS_MAX_IMAGE ((1u << 31) - (4u << 20))
#define EDOS_MAX_STACK (256u << 20)
#pragma pack(push, 1)
typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t flags;
    uint64_t entry_offset;
    uint64_t file_size;      /* Initialized payload after the header */
    uint64_t mem_size;       /* Includes zero-filled tail */
    uint64_t reloc_offset;   /* Absolute file offset */
    uint32_t reloc_count;
    uint32_t stack_size;
    uint64_t preferred_base;
    uint64_t reserved;
} EdosExecHeader;
typedef struct {
    uint32_t magic, exports, imports;
} EdosDynamic;
typedef struct {
    uint32_t rva;
    char name[128];
} EdosExport;
typedef struct {
    uint32_t site, type;
    int64_t addend;
    char library[64], name[128];
} EdosImport;
#pragma pack(pop)
typedef char EdosHeaderSizeCheck[sizeof(EdosExecHeader) == 64 ? 1 : -1];
#endif
