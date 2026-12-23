// build: /Oi
// SsrTryAddEntryPredefinedInfo from p2symtab.obj: ORs the predefined attribute bits of the
// matching entry into a symbol.
#include "pool.h"

struct tagSYMBOL {
    char field_0[4];
    char *name;                 // 0x04
    char field_8[0x18];
    unsigned long field_20;     // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35[0xa];
    unsigned char field_3f;     // 0x3f
};

#pragma pack(push, 1)
struct PredefInfo {
    char *name;                 // 0x00
    unsigned field_4;           // 0x04
    unsigned field_8;           // 0x08
    unsigned char field_c;      // 0x0c
    unsigned field_d;           // 0x0d
    unsigned field_11;          // 0x11
};
#pragma pack(pop)
extern PredefInfo g_10001968[];

int __cdecl strcmp(const char *, const char *);
int __cdecl _strcmpi(const char *, const char *);
int __cdecl strncmp(const char *, const char *, unsigned);
int __cdecl _strnicmp(const char *, const char *, unsigned);
unsigned __cdecl strlen(const char *);

// @ 0x10122890 open 70%
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *s)
{
    if (s->kind != 4)
        return;
    char *name = s->name;
    if (!name)
        return;
    for (unsigned off = 0; off < 0xbd; off += 0x15) {
        PredefInfo *entry = (PredefInfo *)((char *)g_10001968 + off);
        if (entry->field_4 == 0 && entry->field_d == entry->field_4) {
            if (_strcmpi(entry->name, name) != 0)
                continue;
        } else if (strcmp(entry->name, name) != 0)
            continue;
        if (entry->field_d == 0) {
            if (_strnicmp(name, entry->name, strlen(entry->name)) != 0)
                continue;
        } else if (strncmp(name, entry->name, strlen(entry->name)) != 0)
            continue;
        unsigned bits = s->field_20 | entry->field_8;
        unsigned char mask = entry->field_c;
        if (bits != s->field_20)
            s->field_20 = bits;
        if ((s->field_3f | mask) != s->field_3f)
            s->field_3f |= mask;
        if (entry->field_11 != 0)
            return;
    }
}
