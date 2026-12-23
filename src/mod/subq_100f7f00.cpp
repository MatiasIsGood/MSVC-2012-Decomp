// build: ltcg
// @ 0x100f7f00 open 87% layout: the profiled build moved the lazy-init block and the MainMod copy to the cold area and orders the field stores differently; the tail stores of the module list are interleaved with the pops
// ModNew: a new MODULE (a copy of the command-line template, or an empty LTCG one)
// appended to the module list.
#include <string.h>

struct tagILMAP {
    void *cur, *base, *aux;
};
struct tagMOD {
    tagMOD *next;                // 0x000
    void *name;                  // 0x004
    char field_8[4];             // 0x008
    void *symtab;                // 0x00c
    char field_10[0x240];        // 0x010
    int ltcgFileId;              // 0x250
    int ltcgFile;                // 0x254
    int ltcgObj;                 // 0x258
    tagILMAP il[7];              // 0x25c
    void *pch;                   // 0x2b0
    char field_2b4[0x388 - 0x2b4];
    unsigned flags;              // 0x388
    char field_38c[0x3b0 - 0x38c];
};

char *__fastcall getmem(unsigned pool, unsigned size);

extern tagMOD MainMod;
extern tagMOD *ModListHead;
extern tagMOD *g_1030403c;
extern int g_103fa9d4;

tagMOD *__fastcall ModNew(unsigned short *name, int fromLtcg)
{
    if (!(g_103fa9d4 & 1)) {
        g_103fa9d4 |= 1;
        g_1030403c = 0;
    }
    tagMOD *m = (tagMOD *)getmem(4, 0x3b0);
    if (fromLtcg != 0) {
        m->symtab = getmem(4, 0x1000);
        m->flags |= 0x10;
    } else {
        *m = MainMod;
    }
    m->flags &= ~0x40u;
    m->name = name;
    m->next = 0;
    m->ltcgFileId = -1;
    m->ltcgFile = 0;
    m->ltcgObj = 0;
    m->il[0].cur = 0;  m->il[0].base = 0;
    m->il[1].cur = 0;  m->il[1].base = 0;
    m->il[2].cur = 0;  m->il[2].base = 0;
    m->il[3].cur = 0;  m->il[3].base = 0;
    m->il[4].cur = 0;  m->il[4].base = 0;
    m->il[5].cur = 0;  m->il[5].base = 0;
    m->il[6].cur = 0;  m->il[6].base = 0;
    m->pch = 0;
    if (ModListHead == 0) {
        ModListHead = m;
    } else {
        g_1030403c->next = m;
        g_1030403c = m;
    }
    return m;
}
