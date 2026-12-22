#include "tuple.h"
#include "accessors.h"

CHECKED_READ(next)
CHECKED_READ(flags)

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0xc];
    unsigned gen, kill;
    unsigned field_38, liveOut;
};
struct FlowGraph { tagBLOCK *blocks; };
struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};

unsigned NColDdsGetLeafBits(Tuple *, int);

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *root, *next;
    char field_14[0x24];
    tagPAS *members;
    unsigned bits;
    int field_40, field_44;
};
tagPAS *ItfGetPas(unsigned);
int NColDdsIsSafeKill(Tuple *, Tuple *);
void NColDdsDeleteCand(tagSYM *);
int NColDdsRemaining();

// The original tests the union of masks, even for disjoint sets.
static __forceinline void deleteChain(tagSYM *s, unsigned bits)
{
    for (; s; s = s->next)
        if (s->bits | bits)
            NColDdsDeleteCand(s);
}

// @ 0x1017a490 open 97% regalloc: the original keeps the block in ebx and the destination in esi. Here the block spills and the source scan uses a different accumulator. LTCG drops the second argument to NColDdsGetLeafBits.
void NColDdsVerifyLegalRenames(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->blocks; block; block = Read_next(block)) {
        unsigned live = block->liveOut;
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(Read_flags(t) & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = Read_next(dst)) {
                unsigned bits = NColDdsGetLeafBits(dst, 1);
                if (!(live & bits))
                    continue;
                live &= ~bits;
                if (dst->kind == 2 && dst->sym->field_44 && dst == t->dst)
                    continue;
                if (t->prev && NColDdsIsSafeKill(t, t->prev))
                    continue;

                if (dst->kind == KIND_PAS || dst->kind == 6) {
                    tagPAS *p = ItfGetPas(dst->kind == KIND_PAS ? dst->field_24 : dst->field_28);
                    tagPAS *outer = 0;
                    while (p) {
                        tagSYM *sym = p->sym;
                        if (sym->kind == 12) {
                            outer = p;
                            p = sym->members;
                            if (!p) {
                                p = Read_next(outer);
                                continue;
                            }
                            sym = p->sym;
                        }
                        deleteChain(sym, bits);
                        p = Read_next(p);
                        if (!p && outer) {
                            p = Read_next(outer);
                            outer = 0;
                        }
                    }
                } else {
                    deleteChain(dst->sym->root, bits);
                }
                if (!NColDdsRemaining())
                    return;
            }
            for (Tuple *src = t->src; src; src = Read_next(src))
                live |= NColDdsGetLeafBits(src, 0);
        }
    }
}
