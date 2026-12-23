// build: ltcg /GS
// @ 0x101b1580 open 80%
// ModPchAdjustPath from mod.obj: apply the -pchmap table to the PCH name.
// The 2005 source has the same function; the 2012 build uses p2wcsdup and
// an assert instead of ICE.
#include <wchar.h>
#include <string.h>

struct ILMAP {
    void *cur;    // 0x08
    void *base;   // 0x0c
    unsigned aux; // 0x10
};

struct tagPCHFILELIST {
    tagPCHFILELIST *next;   // 0x00
    wchar_t *name;       // 0x04
    ILMAP map;           // 0x08
    wchar_t *path;       // 0x14
    int f18;             // 0x18
    void *owner;         // 0x1c
    unsigned char *id;   // 0x20
};

struct PCHMAPENT {
    PCHMAPENT *next; // 0x00
    wchar_t *from;   // 0x04
    wchar_t *to;     // 0x08
};

extern PCHMAPENT *PchMap;

unsigned short *__fastcall p2wcsdup(unsigned short *s);

extern "C" const unsigned short g_10028ab0[];
__declspec(noreturn) void assert(const unsigned short *, int);

void __fastcall ModPchAdjustPath(tagPCHFILELIST *p)
{
    wchar_t cur[260];
    wchar_t tmp[260];

    if (p->owner == 0 && p->name == p->path) {
        PCHMAPENT *e;
        wcscpy_s(cur, 0x104, p->name);
        for (e = PchMap; e != 0; e = e->next) {
            if (_wcsicmp(e->from, cur) == 0) {
                const wchar_t *s = e->to;
                while (*s != 0)
                    ++s;
                if ((unsigned)(s - e->to) < 0x104) {
                    wcscpy_s(tmp, 0x104, e->to);
                    p->path = (wchar_t *)p2wcsdup((unsigned short *)tmp);
                    break;
                }
                assert(g_10028ab0, 0xa6d);
            }
        }
    }
}
