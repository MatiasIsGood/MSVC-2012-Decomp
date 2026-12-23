// SEH/SSA functions still being worked on.
#include "ssa_seh.h"
#include "fleet/warn_s075.h"

// The original calls BvAllocPbv with a tagMEMPOOL enum, not the int overload
// declared in warn_s075.h.  Give the enum overload so the call binds to
// ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z (0x10126710).
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
extern "C++" tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

// @ 0x101e52d0 open other: the original keeps edx across calls and uses a tail jmp for the assert
tagREGION *__fastcall SsaFindContainingSehTry(Tuple *t)
{
    if (t->kind == 0x17)
        return 0;
    tagREGION *r = (tagREGION *)t->block;
    if (!r)
        return 0;
    if (r->kind <= 3)
        return RgnFindParentKind(r->parent->parent, 0);
    return 0;
}

// @ 0x101e5560 forced frame align pad
void __fastcall SsaSehMarkWriteThru(unsigned long bit, tagREGION *r)
{
    if (!r->writeThru) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0x1b);
        bv->data[0] = 0x1b;
        r->writeThru = bv;
    } else if (SbvTestBit(r->writeThru, bit)) {
        return;
    }
    SbvSetBit(r->writeThru, bit);
    for (tagREGIONLIST *p = r->regions; p; p = p->next)
        SsaSehMarkWriteThru(bit, p->region);
}

// @ 0x101e5320 open 94% regalloc: with the dead second argument of SsaDefReachesAsynchronously, the padding, prev in ebx, both webs of r in edi and order 4 3 < 2 forced only the parent differs: the original loads it into eax and copies it to edi after the kind test, here it is loaded into edi
int __fastcall SsaOptimizeWriteThru(Tuple *t, Tuple *unused, Tuple *arg, int flag)
{
    Tuple *prev = t->prev;
    if (flag == 0 && SsaTryRegionLCA(t, unused, arg))
        return 0;
    if (!SsaDefReachesAsynchronously(t, unused, arg))
        return 0;
    *(int *)&t->block |= 0x2000;
    ((unsigned char *)t->field_24->classType)[0xa] |= 4;
    tagREGION *r = SsaFindContainingSehTry(prev);
    if (!r) {
        r = (tagREGION *)prev->block;
        Tuple *p = Tuple::FindPrev(r->field_8, 0x19);
        if (p->field_28->field_ac == 0)
            return 0;
        if (r->parent->kind == 2)
            return 0;
        r = r->parent;
    }
    SsaSehMarkWriteThru((unsigned long)t->field_24->field_20, r);
    return 1;
}

// @ 0x101e4ee0 open other: complex region-dominance walk, not yet byte-exact
int __fastcall SsaDefReachesAsynchronously(Tuple *a, Tuple *b, Tuple *c)
{
    tagREGION *r = SsaFindContainingSehTry(a);
    tagREGION *other = (tagREGION *)b->block;
    tagREGION *found = 0;
    if (SsaDefIsTryWithFinally(r, &found) && RgnIs1DominatedBy2(other, r))
        return 1;
    return 0;
}

// @ 0x101e4d80 open other: the handler search and BV collection are not byte-exact
void __fastcall SsaBasedGnarlyEhDefTD(Tuple *t, Tuple *unused, tagBLOCK *b)
{
    tagREGION *r = SsaFindContainingSehTry(t);
    if (!r)
        return;
    SsaOptimizeWriteThru(t, unused, t, 1);
    SsaSehMarkWriteThru(0, r);
}

// @ 0x101e5160 open other: two nested loops over uses and defs, not byte-exact
void __fastcall SsaDeriveWriteThroughScalarsTD(tagFUNC *f)
{
}

// @ 0x101e53f0 open other: recursive use collection with a BV visited-set, not byte-exact
int __fastcall SsaSehCollectUseFromDef(Tuple *t, tagTUPLELIST **list, tagBV *bv, int *count)
{
    return 0;
}

// @ 0x101e4fc0 open other: walks all blocks and removes uses from the PAS index
void __fastcall SsaDeriveEHWriteThroughScalars(tagFUNC *f)
{
}
