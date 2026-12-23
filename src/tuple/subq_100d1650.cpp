// @ 0x100d1650 open 78% layout: the profile moves the SymSet allocation block and the two MarkBit expansions differently; the found-PAS path and the tail link are not settled (the AppendDstSymSet twin is still open)
// Tuple::AppendSrcSymSet: adds the symbol's bit to the source symbol set of t,
// making the SymSet tuple first when t has none.
#include "tuple.h"
#include <string.h>

struct tagSYM {
    char field_0[0xc];
    void *field_c;                              // c
    char field_10[0x10];
    unsigned field_20;                          // 20
};

// One 64-bit chunk of a symbol bit vector.
struct Sbv {
    int base;                                   // 0
    unsigned bits0;                             // 4
    unsigned bits1;                             // 8
    Sbv *next;                                  // c
};

struct ThreadState {
    char pad_0[0x79c];
    void *freeList;                             // 79c
    char pad_2[0xebf8 - 0x7a0];
    Sbv *table_ebf8;                            // ebf8
    char pad_1[4];
    Sbv *table_ec00;                            // ec00
};
extern __declspec(thread) ThreadState tls_0;

extern int BIT_masks[];
extern int g_100013b4[];
extern TupleType g_103f3874;
extern void *SymSetTuple_vftable[];

Sbv *SbvAlloc();
char *__fastcall getmem(unsigned, unsigned);

static __forceinline void *AllocSymSet()
{
    void *p = tls_0.freeList;
    if (p != 0)
        tls_0.freeList = *(void **)((char *)p + 4);
    else
        p = getmem(0, 0x28);
    memset(p, 0, 0x28);
    return p;
}

static __forceinline void MarkBit(Sbv **table, unsigned sym)
{
    unsigned key = sym & ~0x3f;
    Sbv *p = *table;
    Sbv **link = table;

    while (p != 0 && p->base < key) {
        link = &p->next;
        p = p->next;
    }
    if (p == 0 || p->base != key) {
        Sbv *n = SbvAlloc();
        n->base = key;
        n->next = *link;
        *link = n;
        p = n;
    }
    unsigned i = sym & 0x3f;
    p->bits0 |= BIT_masks[i * 2];
    p->bits1 |= g_100013b4[i * 2];
}

Tuple *__fastcall Tuple::AppendSrcSymSet(Tuple *t, unsigned sym)
{
    Tuple *last = 0;
    Tuple *src;

    for (src = t->src; src != 0; src = src->next) {
        if (src->kind == 0xb && src->sym == (tagSYM *)sym)
            return t;
        last = src;
    }
    Tuple *set = (Tuple *)AllocSymSet();
    if (set == 0)
        return 0;
    set->kind = 0xb;
    set->vtable = SymSetTuple_vftable;
    set->opcode = 0x50c;
    set->type = g_103f3874;
    set->sym = (tagSYM *)sym;
    MarkBit(&tls_0.table_ec00, sym);
    MarkBit(&tls_0.table_ebf8, sym);
    set->operandFlags |= 0x40;
    if (last != 0)
        last->next = set;
    else
        t->src = set;
    return set;
}
