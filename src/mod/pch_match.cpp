// build: /GS /Zc:wchar_t-
#include <string.h>

struct tagILMAP { char *cursor, *start; };
struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    unsigned short *name;
    char field_8[0x1c];
    char *signature;
};
struct tagMOD {
    char field_0[8];
    unsigned short *name;
    char field_c[0x2a4];
    tagPCHFILELIST *pch;
    char timestamp[8];
    unsigned timestampOffset;
};
tagILMAP *ModGetPchData(tagMOD *);
void nread(tagILMAP *, int, char *);
__declspec(noreturn) void __cdecl fatal(int, ...);
#pragma intrinsic(wcscmp)

// @ 0x101b14e0 open 100% regalloc: after forcing block order the null checks use opposite registers and test the stored signature first
int ModPchMatches(unsigned short *name, char *signature, tagPCHFILELIST *pch)
{
    if (wcscmp(name, pch->name))
        return 0;
    if (!pch->signature != !signature)
        return 0;
    if (signature && memcmp(pch->signature, signature, 8))
        return 0;
    return 1;
}

// @ 0x1012ccf0 forced 0,2/1; frame align pad
void ModCheckPchTimestamp(tagMOD *module)
{
    tagPCHFILELIST *pch = module->pch;
    tagILMAP *map = ModGetPchData(module);
    map->cursor = map->start + module->timestampOffset;
    char timestamp[8];
    nread(map, sizeof(timestamp), timestamp);
    if (memcmp(module->timestamp, timestamp, sizeof(timestamp)))
        fatal(0x17e, pch->name, module->name);
}
