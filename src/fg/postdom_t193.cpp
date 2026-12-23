// Post-dominator bit-vector setup, followed by the correction pass.
struct tagBV;
enum tagMEMPOOL { POOL_TWO = 2 };

struct tagBLOCK {
    char pad_0[4];
    tagBLOCK *prev;         // 4
    char pad_8[0xa0 - 8];
    tagBV *dom;             // a0
    char pad_a4[0xb8 - 0xa4];
    unsigned long number;   // b8
};

struct tagFLOWGRAPH {
    char pad_0[4];
    tagBLOCK *last;         // 4
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;    // 8
};

extern __declspec(thread) unsigned long tls_dc50;

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall FbvInit(tagBV *, tagMEMPOOL pool, unsigned long size);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall FbvSetAll(tagBV *, unsigned long);
void __fastcall FgCorrectPostDominators2(tagFUNC *);

// @ 0x1006f750 open 82% frame: with order:1:11<12 only the padding around the nested call is left (MdmAlignCallTree in the link: a callee and callers with doubles in this file gave it, which the rules exclude; c2force has no line for it)
void __fastcall FgFindPostDominators2(tagFUNC *func)
{
    tagBLOCK *block = func->graph->last;
    tagBV *bv = FbvCreate(POOL_TWO, tls_dc50);
    block->dom = bv;
    FbvSetBit(bv, block->number);
    for (block = block->prev; block; block = block->prev) {
        bv = FbvInit(BvAllocPbv(POOL_TWO), POOL_TWO, tls_dc50);
        block->dom = bv;
        FbvSetAll(bv, tls_dc50);
    }
    FgCorrectPostDominators2(func);
}
