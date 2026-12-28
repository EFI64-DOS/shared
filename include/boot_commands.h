#pragma once

// Starts at the former zero-filled Reserved field (offset 124).
// A zero count keeps older handoffs compatible.
#define BOOT_LINES 4
#define BOOT_LINE_SIZE 128
typedef struct {
    unsigned count;
    char line[BOOT_LINES][BOOT_LINE_SIZE];
    unsigned volumeId; // EFS1 superblock bytes 64..67, zero for older media
    // Firmware-only virtual media disappear after the boot services exit.
    unsigned mediaLow, mediaHigh, mediaSectors;
} BootCommands;
