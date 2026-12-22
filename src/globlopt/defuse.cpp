// build: /O2
// Definition and use chains for the loop optimiser's tracked symbols.
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *instr;
    char field_8[8];
};

struct tagSYM {
    char field_0[0x20];
    unsigned key;
    char field_24[0x38];
    tagGOPTLIST *defs, *uses;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *begin, *end;
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first, *last;
};

struct Segment {
    unsigned base, low, high;
    Segment *next;
};
struct tagBV { Segment *first; };
struct tagSBVNEXTPOS {
    Segment *segment;
    unsigned low, high;
};
struct LoopState {
    char field_0[0xdd8c];
    tagBV *tracked;
    char field_dd90[0xe0];
    tagGOPTLIST *freeList;
};
extern __declspec(thread) LoopState tls_0;
extern const unsigned __int64 BIT_masks[];
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
void GoptListAlloc();

static __forceinline bool tracked(unsigned key)
{
    unsigned base = key & ~63u;
    Segment *s = tls_0.tracked->first;
    while (s && s->base < base)
        s = s->next;
    if (!s || s->base != base)
        return false;
    unsigned __int64 mask = BIT_masks[key & 63];
    return ((s->low & (unsigned)mask) | (s->high & (unsigned)(mask >> 32))) != 0;
}

static __forceinline void record(tagGOPTLIST *&head, Tuple *instr)
{
    tagGOPTLIST *old = head;
    if (!tls_0.freeList)
        GoptListAlloc();
    tagGOPTLIST *entry = tls_0.freeList;
    tls_0.freeList = entry->next;
    entry->instr = instr;
    entry->next = old;
    head = entry;
}

// @ 0x1010e380 open 85% schedule: TLS loads are reversed and the two list insertions and sparse scans use different registers
void LoptCalcDefUse(tagLOOP *loop)
{
    if (!tls_0.tracked->first)
        return;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(tls_0.tracked, &pos); key != ~0ul; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->uses = 0;
        sym->defs = 0;
    }
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        for (Tuple *t = block->begin->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            unsigned char kind = ((unsigned char *)&t->field_24)[1];
            if ((kind >= 1 && kind <= 2) || kind == 0x12)
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                if (((1u << (src->kind & 31)) & 6) && tracked(src->sym->key))
                    record(src->sym->uses, t);
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (((1u << (dst->kind & 31)) & 6) && tracked(dst->sym->key))
                    record(dst->sym->defs, t);
            }
        }
    }
}
