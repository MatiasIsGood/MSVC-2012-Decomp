// build: ltcg /GS
#include "tuple.h"
#include <malloc.h>

struct tagBV;
enum tagMEMPOOL { MP_8 = 8 };
#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    unsigned __int64 *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
void FbvCopy(tagBV *, tagBV *);
void FbvZeroAll(tagBV *);
void FbvOr(tagBV *, tagBV *);
void FbvUnionMinus(tagBV *, tagBV *, tagBV *, tagBV *);
unsigned char FbvCmp(tagBV *, tagBV *);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
unsigned char FbvTestBit(tagBV *, unsigned long);

struct Point {
    unsigned number : 29;
    unsigned flags : 3;
    unsigned char kind : 3;
};
struct tagLSRAINTERVAL {
    tagSYM *sym;
    Point start, end;
    int regId, field_18;
    int count;
    int field_20;
    Point *refs;
};
struct Global {
    char pad_0[0x38];
    unsigned index;
    tagLSRAINTERVAL *interval;
};

struct Edge {
    Edge *next;
    int field_4, field_8;
    tagBLOCK *target;
};
struct tagBLOCK {
    tagBLOCK *prev, *next;
    int field_8;
    Edge *successors;
    char pad_10[0xc];
    Tuple *first, *last;
    tagBV *uses, *defs, *liveIn, *liveOut;
    char pad_34[0x84];
    unsigned number;
};
struct tagFUNC {
    int field_0, field_4;
    tagBLOCK *blocks;
};

struct ThreadState {
    char pad_0[0xdc50];
    unsigned blockCount;
    char pad_dc54[0x10ec];
    unsigned *blockByPosition;
    char pad_ed44[0xc];
    int globalCount;
    Global **globals;
};
__declspec(thread) ThreadState tls_0;

// These walks from tuple/navigation.cpp leave edx free for the interval in the caller.
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

static __forceinline void ExtendInterval(tagLSRAINTERVAL *iv, tagBLOCK *block)
{
    Tuple *start = block->first;
    if (!(start->flags & TUPLE_IS_INSTR))
        start = Tuple::FindNextInstrBB(start);
    if (start && iv->start.number > (unsigned)start->field_2c) {
        iv->start.number = start->field_2c;
        iv->start.kind = 5;
    }
    Tuple *end = block->last;
    if (!(end->flags & TUPLE_IS_INSTR))
        end = Tuple::FindPrevInstrBB(end);
    if (end && iv->end.number < (unsigned)end->field_2c) {
        iv->end.number = end->field_2c;
        iv->end.kind = 5;
    }
}

// Extend intervals across blocks where the value is live both on entry and on exit.
// @ 0x100c9320 open 95% frame: the build saves func at ebp-1c instead of ebp-20, shares the two global table reads and keeps the endpoint updates inline.
void LsraBuildGlobalIntervals(tagFUNC *func)
{
    tagBLOCK **blocks = (tagBLOCK **)_alloca(tls_0.blockCount * sizeof(tagBLOCK *));
    tagBV *out = FbvCreate(MP_8, tls_0.globalCount);
    tagBV *in = FbvCreate(MP_8, tls_0.globalCount);
    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        b->defs = FbvCreate(MP_8, tls_0.globalCount);
        b->liveOut = FbvCreate(MP_8, tls_0.globalCount);
        b->uses = FbvCreate(MP_8, tls_0.globalCount);
        b->liveIn = FbvCreate(MP_8, tls_0.globalCount);
        blocks[b->number] = b;
    }

    for (int i = 0; i < tls_0.globalCount; ++i) {
        unsigned index = tls_0.globals[i]->index;
        tagLSRAINTERVAL *iv = tls_0.globals[i]->interval;
        for (int j = 0; j < iv->count; ++j) {
            Point *ref = &iv->refs[j];
            tagBLOCK *b = blocks[tls_0.blockByPosition[ref->number]];
            if (ref->kind == 1)
                FbvSetBit(b->uses, index);
            else {
                FbvSetBit(b->defs, index);
                FbvClrBit(b->uses, index);
            }
        }
    }

    // The second walk allocates fresh live sets and writes the block table again.
    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        b->liveOut = FbvCreate(MP_8, tls_0.globalCount);
        b->liveIn = FbvCreate(MP_8, tls_0.globalCount);
        FbvCopy(b->liveIn, b->uses);
        blocks[b->number] = b;
    }

    // In = (union of successor inputs minus definitions) plus uses.
    int first = 1;
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->blocks->next->next; b; b = b->next) {
            FbvZeroAll(out);
            for (Edge *e = b->successors; e; e = e->next)
                FbvOr(out, e->target->liveIn);
            if (!first && FbvCmp(out, b->liveOut))
                continue;
            FbvUnionMinus(in, out, b->defs, b->uses);
            tagBV *oldIn = b->liveIn;
            if (FbvCmp(in, oldIn) && (!first || FbvCmp(out, b->liveOut)))
                continue;
            tagBV *temp = b->liveOut;
            b->liveOut = out;
            out = temp;
            b->liveIn = in;
            in = oldIn;
            changed = 1;
        }
        first = 0;
    } while (changed == 1);

    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        tagFBVNEXTPOS pos;
        for (unsigned long i = FbvNextEx(b->liveIn, &pos); i != ~0UL; i = FbvNextEx(0, &pos)) {
            if (FbvTestBit(b->liveOut, i))
                ExtendInterval(tls_0.globals[i]->interval, b);
        }
    }
}
