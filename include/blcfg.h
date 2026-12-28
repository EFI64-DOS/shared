#pragma once

// Freestanding XML plist subset shared by the BIOS and UEFI loaders.
// The caller supplies a NUL-terminated buffer with no embedded NULs.
#define CONFIG_LIMIT 4096
#define PATH_CAP 256
#define DEFAULT_KERNEL "/KERNEL.EXE"
#define KERNEL_LIMIT (32u * 1024 * 1024)

static int consume(const char **cursor, const char *token) {
    const char *s = *cursor;
    while (*token) if (*s++ != *token++) return 0;
    *cursor = s;
    return 1;
}

static int skipTo(const char **cursor, const char *end) {
    while (**cursor) {
        if (consume(cursor, end)) return 1;
        ++*cursor;
    }
    return 0;
}

static void spaces(const char **p) {
    for (;;) {
        while (**p == ' ' || **p == '\t' || **p == '\r' || **p == '\n') ++*p;
        if (!consume(p, "<!--") || !skipTo(p, "-->")) return;
    }
}

static int tag(const char **p, const char *literal) {
    spaces(p);
    return consume(p, literal);
}

#include "boot_commands.h"

#define MENU_MAX 8
typedef struct {
    char title[64];
    char kernel[PATH_CAP];
    BootCommands commands;
} MenuEntry;

typedef struct {
    char kernel[PATH_CAP];
    unsigned count;
    MenuEntry entries[MENU_MAX];
} BootMenu;

static int textValue(const char **p, char *out, unsigned cap) {
    if (!tag(p, "<string>")) return 0;
    unsigned n = 0;
    while (**p && **p != '<') {
        unsigned char c = **p;
        if (n+1 >= cap || c < 32 || c > 126 || c == '&' || c == '>') return 0;
        out[n++] = c;
        ++*p;
    }
    out[n] = 0;
    return n && consume(p, "</string>");
}

static int readPath(const char **p, char *path) {
    if (!textValue(p, path, PATH_CAP) || *path != '/') return 0;
    for (unsigned i = 1; ; ++i) {
        char c = path[i];
        if (c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '|') return 0;
        if (!c || c == '/') {
            if (path[i-1] == '/' || path[i-1] == '.' || path[i-1] == ' ') return 0;
            if (!c) return 1;
        }
    }
}

static int readEntry(const char **p, MenuEntry *entry) {
    if (!tag(p, "<dict>")) return 0;
    while (!tag(p, "</dict>")) {
        if (tag(p, "<key>Title</key>")) {
            if (*entry->title || !textValue(p, entry->title, sizeof entry->title)) return 0;
        } else if (tag(p, "<key>KernelPath</key>")) {
            if (*entry->kernel || !readPath(p, entry->kernel)) return 0;
        } else if (tag(p, "<key>Commands</key>")) {
            BootCommands *commands = &entry->commands;
            if (commands->count || !tag(p, "<array>")) return 0;
            while (!tag(p, "</array>")) {
                if (commands->count == BOOT_LINES ||
                    !textValue(p, commands->line[commands->count], BOOT_LINE_SIZE)) return 0;
                ++commands->count;
            }
            if (!commands->count) return 0;
        } else return 0;
    }
    return *entry->title != 0;
}

static int parseConfig(const char *p, unsigned length, BootMenu *menu) {
    for (unsigned i = 0; i < length; ++i) if (!p[i]) return 0;
    consume(&p, "\xef\xbb\xbf");
    if (tag(&p, "<?xml ") && !skipTo(&p, "?>")) return 0;
    if (tag(&p, "<!DOCTYPE plist ") && !skipTo(&p, ">")) return 0;
    if (!(tag(&p, "<plist version=\"1.0\">") || tag(&p, "<plist>")) ||
        !tag(&p, "<dict>")) return 0;
    while (!tag(&p, "</dict>")) {
        if (tag(&p, "<key>KernelPath</key>")) {
            if (*menu->kernel || !readPath(&p, menu->kernel)) return 0;
        } else if (tag(&p, "<key>Entries</key>")) {
            if (menu->count || !tag(&p, "<array>")) return 0;
            while (!tag(&p, "</array>")) {
                if (menu->count == MENU_MAX || !readEntry(&p, &menu->entries[menu->count])) return 0;
                ++menu->count;
            }
            if (!menu->count) return 0;
        } else return 0;
    }
    if (!*menu->kernel || !tag(&p, "</plist>")) return 0;
    spaces(&p);
    return !*p;
}

#ifndef BLCFG_PARSER_ONLY
enum { MENU_UP = 256, MENU_DOWN };
static void menuClear(void);
static void menuPrint(const char *s);
static int menuKey(void);

static const char *selectKernel(const BootMenu *menu, BootCommands *startup) {
    if (!menu->count) return menu->kernel;
    unsigned selected = 0;
    for (;;) {
        menuClear();
        menuPrint("\r\n    EFI64-DOS    /    Boot menu\r\n    ----------------------------------------\r\n\r\n");
        for (unsigned i = 0; i < menu->count; ++i) {
            char number[] = "1. ";
            number[0] += i;
            menuPrint(i == selected ? "  > " : "    ");
            menuPrint(number);
            menuPrint(menu->entries[i].title);
            menuPrint("\r\n");
        }
        menuPrint("\r\n    Up/Down to select    Enter to boot    Number to launch\r\n");
        int key = menuKey();
        if (key == MENU_UP) selected = (selected + menu->count - 1) % menu->count;
        else if (key == MENU_DOWN) selected = (selected + 1) % menu->count;
        else if (key == '\r') break;
        else if (key >= '1' && (unsigned)(key-'1') < menu->count) {
            selected = key-'1';
            break;
        }
    }
    const MenuEntry *entry = &menu->entries[selected];
    startup->count = entry->commands.count;
    for (unsigned i=0; i<startup->count; ++i)
        for (unsigned j=0; j<BOOT_LINE_SIZE; ++j)
            startup->line[i][j] = entry->commands.line[i][j];
    return *entry->kernel ? entry->kernel : menu->kernel;
}

#endif // BLCFG_PARSER_ONLY
