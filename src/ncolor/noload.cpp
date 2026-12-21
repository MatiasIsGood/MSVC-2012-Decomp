// Whether a lifetime's definition at a position needs no load.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
    char pad2[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28: in the home symbol
    char pad3[0xc];
    unsigned candidate;                             // 0x38
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad[0xc];
    tagNCOLTUPNUMLIST *field_14;                    // 0x14
    char pad2[0x14];
    tagBV *field_2c;                                // 0x2c
};

struct BlockLiveness {
    tagBV *live;                                    // 0x0
    char pad[0x30];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockLiveness *liveness;
    char pad_f64c[4];
    unsigned *blockOf;
    Tuple **instructions;
};
__declspec(thread) AllocatorTls tls_0;

unsigned char SbvTestBit(tagBV *, unsigned long);

static __forceinline int BytesOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

static __forceinline int IsRegOrMem(Tuple *t) { return (1u << t->kind) & 6; }

// @ 0x1006b660 open 89% frame: the original reserves 0x10 bytes and spills life; it keeps the tuple in edx and the destination in esi, the build the other way round
int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned position)
{
    Tuple *t = tls_0.instructions[position];
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    tagSYM *sym = life->sym;
    Tuple *dst;
    for (dst = t->dst; dst; dst = dst->next) {
        if (IsRegOrMem(dst)) {
            tagSYM *s = (tagSYM *)dst->field_24;
            if (s->home == sym->home && (s == sym || BytesOverlap(s, sym)))
                break;
        }
    }
    if (!dst)
        return 0;
    Tuple *src;
    for (src = t->src; src; src = src->next) {
        if (IsRegOrMem(src)) {
            tagSYM *s = (tagSYM *)src->field_24;
            if (s == sym || (s->home == sym->home && BytesOverlap(s, sym)))
                break;
        }
    }
    if (src)
        return 0;
    if ((tagSYM *)dst->field_24 == sym)
        return 1;
    if (life->field_2c && SbvTestBit(life->field_2c, position))
        return 1;
    unsigned block = tls_0.blockOf[position];
    if (SbvTestBit(tls_0.liveness[block].live, sym->candidate))
        return 0;
    for (tagNCOLTUPNUMLIST *use = life->field_14; use; use = use->next) {
        if (use->position == position)
            break;
        if (tls_0.blockOf[use->position] == block)
            return 0;
    }
    return 1;
}
