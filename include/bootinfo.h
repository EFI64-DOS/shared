#ifndef EFI64_DOS_BOOTINFO_H
#define EFI64_DOS_BOOTINFO_H

#include <efi/efi.h>
#include "boot_commands.h"

#define BOOTINFO_MAGIC 0x4546493634444F53ULL // "EFI64DOS"

// El Torito boots have no disk partition. Also set by legacy/bios.asm.
#define BOOT_FROM_CDROM 0xffffffffU

typedef struct _FramebufferInfo {
    UINT64 BaseAddress;       // Gop->Mode->FrameBufferBase
    UINT64 BufferSize;        // Gop->Mode->FrameBufferSize
    UINT32 Width;             // Gop->Mode->Info->HorizontalResolution
    UINT32 Height;            // Gop->Mode->Info->VerticalResolution
    UINT32 PixelsPerScanLine; // Gop->Mode->Info->PixelsPerScanLine (stride!)
    UINT32 PixelFormat;       // EFI_GRAPHICS_PIXEL_FORMAT (BGRR vs RGBR)
} FramebufferInfo;

typedef struct _MemoryMapInfo {
    EFI_MEMORY_DESCRIPTOR *Map; // Pointer to memory map buffer
    UINTN MapSize;              // Total size in bytes
    UINTN DescriptorSize;       // Size of each descriptor entry
    UINT32 DescriptorVersion;   // Descriptor format version
} MemoryMapInfo;

typedef struct _BootInfo {
    UINT64 Magic;                           // BOOTINFO_MAGIC
    FramebufferInfo Framebuffer;            // Linear framebuffer
    MemoryMapInfo MemoryMap;                // Full physical RAM map
    EFI_RUNTIME_SERVICES *RuntimeServices;  // Valid after ExitBootServices()
    VOID *AcpiRsdp;                         // ACPI 2.0 RSDP pointer
    UINT64 KernelBase;                      // Kernel load base
    UINT64 KernelSize;                      // Kernel image size
    UINT64 HeapBase;                        // Pre-allocated kernel heap base
    UINT64 HeapSize;                        // Pre-allocated kernel heap size in bytes
    UINT32 BootDrivePartitionLba;           // Boot partition starting LBA or BOOT_FROM_CDROM
    BootCommands Startup;
} BootInfo;


#endif //EFI64_DOS_BOOTINFO_H
