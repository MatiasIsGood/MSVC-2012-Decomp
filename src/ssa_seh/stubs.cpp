// SEH/SSA functions still being worked on.
#include "ssa_seh.h"
#include "fleet/warn_s075.h"

// The original calls BvAllocPbv with a tagMEMPOOL enum, not the int overload
// declared in warn_s075.h.  Give the enum overload so the call binds to
// ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z (0x10126710).
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
extern "C++" tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

tagREGION *__fastcall SsaFindContainingSehTry(Tuple *t);       // findcontainingsehtry.cpp
int __fastcall SsaOptimizeWriteThru(Tuple *t, Tuple *unused, Tuple *arg, int flag);  // seh.cpp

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
