// @ 0x10180fb0 open 83% regalloc: frame not 8-aligned (original has and esp,-8 and a 0x1c frame with esp-relative locals); pred/tuple walks reconstructed from the 2005 reference and the listing, the src-leaf special cases only approximately
// PtInlProcessInlBlockForBenefit: walks a block and its selected predecessors,
// counting how often each parameter is needed for the partial-inline decision.
#include "tuple.h"

struct tagBV;
struct tagEDGE;
struct tagBLOCK {
    char field_0[8];
    tagEDGE *preds;        // 8
    char field_c[8];
    unsigned flags;        // 0x18
    Tuple *first;          // 0x1c
    Tuple *end;            // 0x20
};
struct tagEDGE {
    char field_0[4];
    tagEDGE *nextPred;     // 4
    tagBLOCK *src;         // 8
};
struct tagSYM {
    int field_0;           // 0 (type bits)
    char field_4[4];
    unsigned char kind;    // 8
    char field_9[3];
    tagSYM *base;          // 0xc
    tagSYM *equivNext;     // 0x10
    char field_14[4];
    Tuple *field_18;       // 0x18
    char field_1c[4];
    int key;               // 0x20
    long size;             // 0x24
    long offset;           // 0x28
};

int SbvTestBit(tagBV *, unsigned);
void SbvSetBit(tagBV *, unsigned);
unsigned get_opcode(Tuple *);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, tagBV **);
int PtInlIsConstantExpr(Tuple *);
int GetParameterNumberFromSym(Tuple *, tagSYM *);

void __fastcall PtInlProcessInlBlockForBenefit(tagBLOCK *blk, tagBV *a, tagBV *b, Tuple *entryT,
                                               int *const counts)
{
    blk->flags |= 4;
    for (tagEDGE *arc = blk->preds; arc; arc = arc->nextPred) {
        tagBLOCK *p = arc->src;
        if ((p->flags & 1) && !(p->flags & 4))
            PtInlProcessInlBlockForBenefit(p, a, b, entryT, counts);
    }
    for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int cur = 0;
        for (Tuple *l = t->src; l; l = l->next) {
            if (l->kind == 3) {
                tagSYM *s = (tagSYM *)l->field_24;
                if (s->kind == 4 || s->kind == 5 || s->kind == 6 || s->kind == 3)
                    SbvSetBit(b, s->base->key);
            } else {
                unsigned bit = 1u << (l->kind & 0x1f);
                if (t->opcode != 0x50d && t->opcode != 0x524 && t->opcode != 0x53d &&
                    (bit & 0x180) == 0 && (bit & 0x18) == 0) {
                    if ((bit & 6) != 0 && (cur == 0 || (l->operandFlags & 0x20) != 0)) {
                        tagSYM *sym = 0;
                        tagBV *ps = 0;
                        if (InlParamBasedSrc(l, t, &sym, &ps) != 0 && sym != 0 &&
                            SbvTestBit(ps, sym->key) == 0) {
                            if (cur == 0) {
                                cur = GetParameterNumberFromSym(entryT, sym);
                            } else {
                                counts[GetParameterNumberFromSym(entryT, sym) - 1]++;
                            }
                            continue;
                        }
                    }
                    cur = -1;
                }
            }
        }
        if (cur != 0 && cur != -1)
            counts[cur - 1]++;
        for (Tuple *l = t->dst; l; l = l->next) {
            if (l->kind == 2) {
                tagSYM *s = (tagSYM *)l->field_24;
                if ((s->kind == 4 || s->kind == 5 || s->kind == 6 || s->kind == 3) &&
                    !s->field_18 && !PtInlIsConstantExpr(t)) {
                    unsigned tyClass = (unsigned)s->field_0 >> 12 & 0x1f;
                    if (tyClass == 6 || tyClass == 7) {
                        SbvSetBit(b, s->base->key);
                    } else {
                        for (tagSYM *m = s->base; m; m = m->equivNext)
                            if (s->offset <= m->offset && m->offset + m->size <= s->offset + s->size)
                                SbvSetBit(a, m->key);
                    }
                }
            }
        }
    }
}

