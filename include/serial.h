//
// Created by Jiamei on 2026/12/16.
//

#ifndef EFI64_DOS_SERIAL_H
#define EFI64_DOS_SERIAL_H

#include <efi/efi.h>

#define COM1 0x3F8

void outb(UINT16 port, UINT8 val);
UINT8 inb(UINT16 port);
void SerialInit(void);
void SerialPutChar(CHAR8 ch);

#endif
