// @ 0x10044c30 open 84% regalloc: original keeps f in ebx and t in [ebp-4] and caches src->last in [ebp+8]; ours swaps those and keeps the cold fall-through fixup inline
// PtInlRedirect: makes arc e leave src for nb instead, rewriting the branch that reaches dst
// (or inserting a jump when src fell through).
#include "tuple.h"

struct tagFUNC;
struct tagSYMBOL;

struct tagARC {
    char pad_0[8];
    tagBLOCK *src;                  // 0x08
    tagBLOCK *dst;                  // 0x0c
};

struct tagBLOCK {
    tagARC *succs;                  // 0x00 (n.succs)
    char pad_4[0x14];
    int flags;                      // 0x18 (n.flags)
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *lbl);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *b);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *src, tagBLOCK *dst, Tuple *prev, tagFUNC *f);
void __fastcall FgChangeSink(tagARC *e, tagBLOCK *nb, tagFUNC *f);

// Returning the mask from a local keeps the full-width `and edx, imm` instead of `test edx, imm`.
static __forceinline int BranchMask(unsigned char kind)
{
    int mask = (1 << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

void __fastcall PtInlRedirect(tagFUNC *f, tagARC *e, tagBLOCK *nb)
{
    Tuple *t = Tuple::FindNextBB(e->dst->first, 0x1a);
    if (t) {
        tagBLOCK *src = e->src;
        Tuple *p = Tuple::FindPrevInstrBB(src->end);
        Tuple *br = 0;
        if (p && BranchMask(p->kind))
            br = FgIsTransferTarget(p, t);
        if (!br && src->succs != (tagARC *)nb) {
            tagBLOCK *ft = FgBreakFallThrough(src, e->dst, src->end->prev, f);
            if (src->flags & 1)
                ft->flags |= 1;
            if (src->flags & 2)
                ft->flags |= 2;
            br = FgIsTransferTarget(Tuple::FindPrevInstrBB(ft->end), t);
        }
        if (br) {
            Tuple *label = Tuple::FindNextBB(nb->first, 0x1a);
            if (!label)
                label = FgMakeLabelInBlock(newlabel(), nb);
            Tuple::ReplaceBranchTarget(br, label, 1);
        }
    }
    FgChangeSink(e, nb, f);
}
