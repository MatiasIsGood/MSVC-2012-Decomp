// @ 0x100f5450 open 18%
// LiModuleEnd from list.obj: finish every module's listing and close its buffers.
// Logic from the 2005 source (c2/list.c); the 2012 version collects the buffers in a
// map<tagMOD *, set<LISTER_BUFFER *, ListBufferSorter> > first and prints them after.
#include "pool.h"

struct tagMOD {
    char field_0[4];
    int field_4;                   // 0x04
    tagMOD *next;                  // 0x00
    char field_8[0x38c];
    unsigned field_394;            // 0x394
};
struct LISTER_BUFFER;
struct tagSYMBOL;
struct LiContext { int field_0; };

extern int g_103e7f64;
extern tagMOD *ModListHead;

void freemem(unsigned);
void LiPrintSegEnd();
void LiPrintEnd();
void Unspill(LISTER_BUFFER *);
tagSYMBOL *sub_101ce7e0(tagMOD *);
void Print(tagSYMBOL *);

typedef void (*WalkFn)(void *, LiContext *);
void walk_syms_with_context(WalkFn, LiContext *, int, int);
void LiInsertListerBuffer(void *, LiContext *);

void __fastcall LiModuleEnd()
{
    if (g_103e7f64 == 0) {
        freemem(8);
        return;
    }
    // tls state: the listing tables
    LiPrintSegEnd();
    for (tagMOD *mod = ModListHead; mod != 0; mod = mod->next) {
        if (!(mod->field_394 & 1))
            continue;
        // remember the module's buffer set
    }
    LiContext ctx;
    walk_syms_with_context(LiInsertListerBuffer, &ctx, 0, 0);
    for (tagMOD *mod = ModListHead; mod != 0; mod = mod->next) {
        if (!(mod->field_394 & 1))
            continue;
        for (LISTER_BUFFER *buf = 0; buf != 0; buf = 0) {
            Unspill(buf);
            tagSYMBOL *sym = sub_101ce7e0(mod);
            Print(sym);
        }
    }
    LiPrintEnd();
}
