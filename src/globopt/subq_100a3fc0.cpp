// @ 0x100a3fc0 open 70% regalloc: the 2005 body (SbvTestBit on s->key, then the true/false assertion-table loops with HshMakeSrcList(2,a,b) and HshFindEntry(HshGetKeyDet(op,ty),op,ty)) is reproduced with the 2012 inline key helper walking tls_e2b4; the original keeps h/ty/a/b in ebx/esi/edx and spills more locals (frame 0x2c vs our 0x20), so registers and slots differ
#include "tuple.h"

struct tagBV;
struct tagSBVNODE;
struct tagBV { tagSBVNODE *head; };
struct tagSBVNODE {
    unsigned base;                 // 0x00
    unsigned lo;                   // 0x04
    unsigned hi;                   // 0x08
    tagSBVNODE *next;              // 0x0c
};
struct tagHSH {
    char pad_0[4];
    unsigned long opcode;          // 0x04
    TupleType ty;                  // 0x08
    Tuple *srcs;                   // 0x0c
};
struct tagSYM {
    char field_0[0x1c];
    tagHSH *hsh;                   // 0x1c
    unsigned long key;             // 0x20
};
struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *sym;                   // 0x10
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) Tuple *tls_e2b4[0x200];
extern "C" const unsigned __int64 BIT_masks[];
extern "C" const unsigned __int64 g_100013b4[];

const unsigned long *__fastcall HshGetTrueAssertionOpcodeTable(unsigned long opcode);
const unsigned long *__fastcall HshGetFalseAssertionOpcodeTable(unsigned long opcode);
void __cdecl HshMakeSrcList(unsigned count, ...);
tagHASHENTRY *__fastcall HshFindEntry(unsigned hash, unsigned long key, TupleType type);

static __forceinline bool SbvTestBit(tagBV *bv, unsigned bit)
{
    tagSBVNODE *node = bv->head;
    unsigned base = bit & ~0x3f;
    while (node && node->base < base)
        node = node->next;
    if (!node || node->base != base)
        return false;
    unsigned __int64 bits = ((unsigned __int64)node->hi << 32) | node->lo;
    return (bits & ((unsigned __int64)1 << (bit & 0x3f))) != 0;
}

// The key of a hash entry whose leaves are all references: the dense switch over the leaf kinds.
static __forceinline unsigned HshGetKeyDet(unsigned long opcode, TupleType ty)
{
    unsigned key = (ty.bits & 0xfff) + (unsigned)opcode;
    int i = 0;
    for (Tuple *l = tls_e2b4[0]; l; l = tls_e2b4[++i]) {
        unsigned v;
        switch (l->kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            v = l->sym->key;
            break;
        default:
            v = l->sym->key;
            break;
        }
        key += v;
    }
    return key % 101;
}

// 1 = the assertion s is known true, 2 = known false, 3 = unknown.
int __fastcall GoptDetermineCondition(tagBV *avail, tagSYM *s)
{
    if (SbvTestBit(avail, s->key))
        return 1;
    tagHSH *h = s->hsh;
    Tuple *a = h->srcs;
    Tuple *b = a->next;
    TupleType ty = h->ty;
    const unsigned long *tab = HshGetTrueAssertionOpcodeTable(h->opcode);
    for (unsigned long op = *tab; op; op = *tab) {
        tab++;
        HshMakeSrcList(2, a, b);
        tagHASHENTRY *e = HshFindEntry(HshGetKeyDet(op, ty), op, ty);
        if (e && e->sym && SbvTestBit(avail, e->sym->key))
            return 1;
    }
    tab = HshGetFalseAssertionOpcodeTable(h->opcode);
    for (unsigned long op = *tab; op; op = *tab) {
        tab++;
        HshMakeSrcList(2, a, b);
        tagHASHENTRY *e = HshFindEntry(HshGetKeyDet(op, ty), op, ty);
        if (e && e->sym && SbvTestBit(avail, e->sym->key))
            return 2;
    }
    return 3;
}
