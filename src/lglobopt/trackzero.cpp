// Tracking which computed values stay zero as tuples are folded.
#include "accessors.h"

CHECKED_READ(b)
CHECKED_READ(a)

struct tagBLOCK;
struct Tuple;

struct tagFUNC {
    char pad_0[8];
    tagBLOCK *blocks;                    // +8, list head
};

struct OpInfo {
    char pad_0[0xb8];
    unsigned index;                      // +0xb8
};
struct Tuple {
    Tuple *next;                         // +0
    char pad_4[4];
    OpInfo *opcode;                      // +8
};
struct tagBLOCK {
    tagBLOCK *next;                      // +0
    char pad_4[4];
    Tuple *tuples;                       // +8
    char pad_c[0xb8 - 0xc];
    unsigned index;                      // +0xb8
};
struct Pbv {
    unsigned *bits;                      // +0
    unsigned flags;                      // +4
};
struct Track {
    Pbv *a;                              // +0
    Pbv *b;                              // +4
    unsigned done, flag_c, up1, up2, up3; // +8 .. +0x18
};
struct Fbv {
    unsigned *bits;                      // +0
    unsigned flags;                      // +4
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ed28;

void *__fastcall getmem(int pool, unsigned size);
Pbv *__fastcall BvAllocPbv();
Fbv *__fastcall FbvCreate(int pool, unsigned size);
void __fastcall FbvSetAll(Fbv *, unsigned);
unsigned char __fastcall FbvCmp(Fbv *, Pbv *);
void __fastcall FbvZeroAll(Fbv *);
void __fastcall BvFreePbv(Fbv *);
void __fastcall LgoEvaluateZero(tagBLOCK *, Track *, Fbv *, unsigned);
void __fastcall LgoPostProcess(void *);
unsigned __fastcall LgoEvaluateUpperBits(tagBLOCK *, unsigned, void *);

static void copyBits(Pbv *dst, Fbv *src)
{
    unsigned n = ((src->flags >> 8) + 0x3f) >> 6;
    unsigned *d = dst->bits, *s = src->bits;
    while (n--) { *d++ = *s++; *d++ = *s++; }
}
static void andBits(Fbv *dst, Pbv *src)
{
    unsigned n = ((src->flags >> 8) + 0x3f) >> 6;
    unsigned *d = dst->bits, *s = src->bits;
    while (n--) { *d++ &= *s++; *d++ &= *s++; }
}

// @ 0x1006ef20 open 71% other: the original is a 797-byte fixpoint walk with 56 bytes in the cold area; the compiler here keeps the upper-bit test and the FbvCmp fallbacks in the main path and cannot place the profiled block order
void __fastcall LgoTrackZero(tagFUNC *func)
{
    unsigned count = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next)
        b->index = count++;

    Track **tracks = (Track **)getmem(8, count * 4);
    for (unsigned i = 0; i < count; ++i) {
        Track *tr = (Track *)getmem(8, 0x1c);
        tracks[i] = tr;
        tr->a = BvAllocPbv();
        Read_a(tr)->flags |= 0x4000;
        Read_a(tr)->bits = (unsigned *)getmem(9, 8);
        Read_a(tr)->flags = (Read_a(tr)->flags & ~0xffu) | 9;
        tr->b = BvAllocPbv();
        Read_b(tr)->flags |= 0x4000;
        Read_b(tr)->bits = (unsigned *)getmem(9, 8);
        Read_b(tr)->flags = (Read_b(tr)->flags & ~0xffu) | 9;
        tr->done = tr->flag_c = tr->up1 = tr->up2 = tr->up3 = 0;
    }

    tls_ed28 = 0;
    Fbv *fbv = FbvCreate(9, 0x40);
    bool changed = false;

    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        Track *bt = tracks[b->index];
        FbvSetAll(fbv, 0x40);
        unsigned merged = 0;
        for (Tuple *t = b->tuples; t; t = t->next) {
            Track *tt = tracks[t->opcode->index];
            andBits(fbv, Read_b(tt));
            merged |= tt->up3;
        }
        copyBits(Read_a(bt), fbv);
        if (bt->done) {
            unsigned bits = merged ? LgoEvaluateUpperBits(b, merged, b) : 0;
            if (bits != bt->up2) { changed = true; bt->up2 = bits; }
            continue;
        }
        LgoEvaluateZero(b, bt, fbv, merged);
        if (!bt->flag_c && FbvCmp(fbv, Read_b(bt))) {
            copyBits(Read_b(bt), fbv);
            bt->done = 1;
            changed = true;
        } else if (bt->flag_c) {
            FbvZeroAll(fbv);
        }
    }

    if (changed) {
        for (tagBLOCK *b = func->blocks; b; b = b->next) {
            Track *bt = tracks[b->index];
            for (void *p = (void *)bt->up1; p; p = *(void **)p)
                LgoPostProcess(p);
        }
    }
    BvFreePbv(fbv);
}
