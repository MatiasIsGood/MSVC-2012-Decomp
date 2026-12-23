// Tuple::AppendDstSymSet: adds the symbol's bit to the destination symbol set of t,
// making the SymSet tuple first when t has none.
#include "tuple.h"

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
    char pad_0[0xebf8];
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

#pragma warning(disable: 4483)
extern "C" void *__fastcall __identifier("??2Tuple@@CIPAXIW4tagMEMPOOL@@@Z")(unsigned size, int pool);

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

// @ 0x100d17d0 open 80% regalloc: the dst scan is rotated (ours tests at the bottom), and the found path's return value and the bit-table walk order differ; the SymSet allocation goes through the exact Tuple::operator new name
Tuple *__fastcall Tuple::AppendDstSymSet(Tuple *t, unsigned sym)
{
    Tuple *last = 0;
    Tuple *dst;

    for (dst = t->dst; dst != 0; dst = dst->next) {
        if (dst->kind == 0xb && dst->sym == (tagSYM *)sym)
            return t;
        last = dst;
    }
    Tuple *set = (Tuple *)__identifier("??2Tuple@@CIPAXIW4tagMEMPOOL@@@Z")(0x28, 0);
    if (set == 0)
        return 0;
    set->kind = 0xb;
    set->vtable = SymSetTuple_vftable;
    set->opcode = 0x50c;
    set->type = g_103f3874;
    set->sym = (tagSYM *)sym;
    MarkBit(&tls_0.table_ec00, sym);
    MarkBit(&tls_0.table_ebf8, sym);
    *(unsigned *)((char *)set + 0x1c) |= 0x40;
    if (last != 0)
        last->next = set;
    else
        t->dst = set;
    return set;
}



