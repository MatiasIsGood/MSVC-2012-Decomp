// Vectoriser: scalar invariance in user variables.
#include "vect.h"
#include "flowblocks.h"

struct VectBlock { char pad[0xac]; Tuple *field_ac; };
static Tuple *&Info20(VectInfo *info) { return *(Tuple **)((char *)info + 0x20); }
static Tuple *&At24(Tuple *t) { return *(Tuple **)((char *)t + 0x24); }

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int regKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10174dc0 open 85% regalloc: the second kind shift is merged into the first (test eax, eax after one and eax, 6 where the original shifts twice), other and kind sit in ebx and dl where the original keeps them in edx and bl, p->prev is loaded and tested in a register where the original compares it in memory and loads it again, and the false and true returns are not moved to the cold area
bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *other)
{
    VectInfo *info = (VectInfo *)other->field_3c;
    if (t == Info20(info))
        return false;
    const unsigned char kind = t->kind;
    // The kind test stands twice in the original (two shifts), as two inlined tests of the same mask would.
    if (regKindMask(kind) && regKindMask(kind) && At24(t)->prev == 0) {
        Tuple *p = t->prev;
        if (p && p->prev && p->prev->kind == 0x1f) {
            Tuple *q = p->prev;
            VectInfo *scope = (VectInfo *)q->prev->field_3c;
            if (Info20(scope) == q && Info20(info) == q)
                return false;
        }
    }
    if (kind != 2)
        return false;
    if (*(unsigned char *)((char *)At24(t) + 8) == 3)
        return false;
    Tuple *src = t->prev;
    if (!src)
        return false;
    Tuple *prev = src->prev;
    if (prev->kind == 0x17)
        return true;
    tagBLOCK *block = Tuple::FindBlock(prev);
    return ((VectBlock *)block)->field_ac != other;
}
