// @ 0x1013d7e0 open 95% regalloc: original keeps prev, name and out in four stack slots; ours keeps prev in a register and schedules the AssemblyList load later
// build: /Oi ltcg
// int __fastcall CoffAddAssembly(char *name, tagASSEMBLYLIST **out) from coff.obj:
// find the assembly by its UTF-8 name, else widen the name and append a new entry.
// Logic from the 2005 reference source (same function there); field offsets from the listing.
#include <string.h>

struct tagASSEMBLYLIST {
    char *name8;                 // 0x00 UTF-8 name as given
    wchar_t *name;               // 0x04 display name
    unsigned short *wname;       // 0x08 name widened to UTF-16
    unsigned token;              // 0x0c
    char scope[0x34];            // 0x10 .. 0x44
    int f44;                     // 0x44
    tagASSEMBLYLIST *next;       // 0x48
};

tagASSEMBLYLIST *AssemblyList;

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned CodePage, unsigned long dwFlags, const char *lpMultiByteStr,
    int cbMultiByte, unsigned short *lpWideCharStr, int cchWideChar);

int __fastcall CoffAddAssembly(char *name, tagASSEMBLYLIST **out)
{
    tagASSEMBLYLIST *prev = 0;
    tagASSEMBLYLIST *p;

    for (p = AssemblyList; p; prev = p, p = p->next) {
        if (strcmp(p->name8, name) == 0) {
            if (out)
                *out = p;
            return 0;
        }
    }
    {
        int len = (int)strlen(name);
        unsigned short *w = (unsigned short *)getmem(4, len * 2 + 2);
        tagASSEMBLYLIST *a;
        MultiByteToWideChar(65001, 0, name, -1, w, len + 1);
        a = (tagASSEMBLYLIST *)getmem(4, 0x4c);
        a->name8 = name;
        a->wname = w;
        a->next = 0;
        a->f44 = 0;
        if (!prev)
            AssemblyList = a;
        else
            prev->next = a;
        if (out)
            *out = a;
    }
    return 1;
}
