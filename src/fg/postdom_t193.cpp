// build: ltcg /Ob1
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

struct ThreadState {
    char pad_80[0xdc50 - 0x80];
    unsigned long blockCount;   // dc50
};
extern __declspec(thread) ThreadState tls_80;

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagBV *__fastcall FbvInit(tagBV *, tagMEMPOOL pool, unsigned long size);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall FbvSetAll(tagBV *, unsigned long);
void __fastcall FgCorrectPostDominators2(tagFUNC *);

// Stand-ins for the rest of the program. The link keeps the stack 8-byte aligned at a call when the callee has doubles and
// every caller above is aligned: that is the original's `push ecx` around the nested BvAllocPbv. A function whose address
// is taken aligns the stack itself.
extern double Weight, Total;
void *Allocate(tagMEMPOOL, unsigned);

__declspec(noinline) tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool)
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    return (tagBV *)Allocate(pool, 8);
}

// @ 0x1006f750 forced order 1 11 < 12
void __fastcall FgFindPostDominators2(tagFUNC *func)
{
    tagBLOCK *block = func->graph->last;
    tagBV *bv = FbvCreate(POOL_TWO, tls_80.blockCount);
    block->dom = bv;
    FbvSetBit(bv, block->number);
    for (block = block->prev; block; block = block->prev) {
        bv = FbvInit(BvAllocPbv(POOL_TWO), POOL_TWO, tls_80.blockCount);
        block->dom = bv;
        FbvSetAll(bv, tls_80.blockCount);
    }
    FgCorrectPostDominators2(func);
}

void FgFindAll(tagFUNC *func, tagMEMPOOL pool)
{
    volatile double weight = Weight, total = Total;
    Total = weight + total;
    BvAllocPbv(pool);
    FgFindPostDominators2(func);
}
extern void (*const FgFindAllPointer)(tagFUNC *, tagMEMPOOL) = FgFindAll;
