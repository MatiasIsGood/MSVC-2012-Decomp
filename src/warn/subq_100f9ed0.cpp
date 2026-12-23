// @ 0x100f9ed0 open 82% regalloc: TLS array access differs (fs:[0x2c]+0x11550 vs our tls_11558 at fs:[0]) and the profile rotated the block loop
// int __fastcall False4700(tagFUNC *f, tagBLOCK *b, unsigned long idx) from warn.obj:
// is the use of auto sym idx a false C4700 (a block reaching b defines it, or b loops
// through a question). Logic from the 2005 reference source; offsets from the listing.
#include "tuple.h"

struct tagSYM;
struct tagBLOCK;

struct FBV { unsigned long *bits; };                 // bit vector, two dwords per word

struct BlockList { tagBLOCK *first; };
struct TupleList { Tuple *field_0; Tuple *first; };

struct tagFUNC {
    char field_0[8];
    BlockList *blocks;                              // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x18];
    TupleList *tuples;                              // 0x1c
    Tuple *end;                                     // 0x20
    char field_24[0x78];
    FBV *dom;                                       // 0x9c
    char field_a0[8];
    FBV *reach;                                     // 0xa8
    char field_ac[4];
    void *lploop;                                   // 0xb0
    char field_b4[4];
    int number;                                     // 0xb8
};

extern __declspec(thread) tagSYM **tls_11558;       // WrnAutoSyms
extern const unsigned long BIT_masks[64];
extern const unsigned long g_100013b4[64];          // high half of the masks, no public name

int __fastcall WrnHasDefOfAutoSym(Tuple *, tagSYM *);
int __fastcall WrnQuestionIsC4701(tagBLOCK *, tagSYM *);

// FbvTestBit, inlined: the two halves of the 64-bit mask come from two arrays.
static __forceinline bool WarnFbvTestBit(unsigned n, FBV *v)
{
    return ((v->bits[2 * (n >> 6)] & BIT_masks[n & 63])
          | (v->bits[2 * (n >> 6) + 1] & g_100013b4[n & 63])) != 0;
}

int __fastcall False4700(tagFUNC *f, tagBLOCK *b, unsigned long idx)
{
    tagSYM *s = tls_11558[idx];
    tagBLOCK *o;
    for (o = f->blocks->first; o != 0; o = o->next) {
        int num = o->number;
        if (num == -1 || !WarnFbvTestBit(num, b->reach))
            continue;
        if (o != b) {
            if (!WarnFbvTestBit(b->number, o->dom)) {
                Tuple *t;
                for (t = o->tuples->first; t != o->end; t = t->next) {
                    if ((t->flags & 1) != 0 && *(unsigned char *)((char *)t + 0x25) != 0
                        && WrnHasDefOfAutoSym(t, s) != 0)
                        return 1;
                }
            }
        } else if (o->lploop != 0 && WrnQuestionIsC4701(o, s))
            return 1;
    }
    return 0;
}
