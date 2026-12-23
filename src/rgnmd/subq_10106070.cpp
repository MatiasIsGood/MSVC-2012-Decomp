// @ 0x10106070 open 82%
// build: /Oy
// Closes a funclet region: builds the funclet's symbol/entry and hooks it into
// the tuple stream before the region's start tuple.
#include "regions.h"

struct tagSYMTAB;
// The fields of tagFUNC this function touches (regions.h keeps the rest opaque).
struct FuncletView {
    tagSYMBOL *symbol;                             // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                           // 0x08
    char field_c[0x20];
    tagREGION *region;                             // 0x2c
    RegionList *regions;                           // 0x30
    char field_34[0xb0];
    unsigned flags;                                // 0xe4
};
struct FuncletCtx {
    char field_0[4];
    char *name;                                    // 0x04
    char field_8[4];
    tagSYMBOL *base;                               // 0x0c
    char field_10[8];
    tagSYMTAB *symbols;                            // 0x18
};

extern __declspec(thread) int tls_119e8;
extern __declspec(thread) tagFUNC *volatile tls_dccc;
extern char *g_1001b460;
extern char *g_1001b458;
extern char *g_10042040;

#define W_CTX() (*(FuncletCtx **)tls_dccc)

char *RgnMakeScopedName(const char *name, const char *scope, int index);
tagSYMBOL *RgnMakeFuncletEntry(char *name, tagSYMBOL *base, int);
tagFUNC *EhMakeFunclet(tagSYMBOL *symbol, tagSYMTAB *symbols);
void RgnMdPrepFunclet(tagREGION *region, tagFUNC *func);
tagSYMBOL *__fastcall symadd(tagSYMBOL *sym, int key);

void __fastcall RgnMdCloseFunclet(Tuple *t, tagREGION *r)
{
    char *name;
    if (r->kind == 8 || r->kind == 6 || r->kind == 5 || r->kind == 7) {
        if (r->kind == 5)
            name = g_10042040;
        else if (r->kind == 6)
            name = g_1001b458;
        else
            name = g_1001b460;
    } else {
        r->start = 0;
        return;
    }
    tagFUNC *funclet = EhMakeFunclet(
        RgnMakeFuncletEntry(RgnMakeScopedName(W_CTX()->name, name, tls_119e8++),
                            W_CTX()->base, (int)W_CTX()),
        W_CTX()->symbols);
    FuncletView *fv = (FuncletView *)funclet;
    fv->flags &= ~0x20000;
    Tuple *p = t->prev;
    if (p->kind == 0x16) {
        if (p->opcode == 0x59f)
            p = p->prev;
    }
    Tuple::MoveRangeBefore(*(Tuple **)(*(char **)(*(char **)((char *)funclet + 8) + 4) + 0x20),
                           r->start, p);
    fv->regions = 0;
    fv->region = r;
    r->funclet = funclet;
    RgnMdPrepFunclet(r, funclet);
    fv->symbol = symadd(fv->symbol, 0);
}
