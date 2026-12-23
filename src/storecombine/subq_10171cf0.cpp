// storecombine: are two SSA sources compatible for combining their stores?
// @ 0x10171cf0 open 76% other: reg-path shape (kind/reg gate duplicated, mask not folded) and 0xc frame not reproduced; profile block order 76%
#include "chain_table.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;     // 8
    char pad_9[0x17];
    unsigned number;        // 0x20
};

struct SSAUSEVEC {
    int count;              // 0
    int field_4;            // 4
    void *uses;             // 8
};

extern const unsigned long RegAttrib[];
extern __declspec(thread) SSAUSEVEC *tls_114cc;

int __fastcall PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int __fastcall MscIsFloatOrVectorConstant(Tuple *t, void *value);
int __fastcall PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);

static __forceinline int kindMaskOf(unsigned kind, unsigned mask)
{
    int m = (1u << kind) & mask;
    if (!m)
        return 0;
    return m;
}

static __forceinline int hasDefinition(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!kindMaskOf(kind, 6) && !kindMaskOf(leaf->kind, 0x60))
        return 0;
    if (kind == 1 && leaf->sym && leaf->sym->kind == 1 && (RegAttrib[leaf->sym->number] & 4))
        return 0;
    return leaf->ud_link != 0;
}

int __fastcall PpSsaAreSrcsCompatible(Tuple *a, Tuple *b, long offset, Chaintbl &chain)
{
    if (!hasDefinition(b) || !hasDefinition(a))
        return 0;
    Tuple *db = b->ud_link;
    Tuple *da = a->ud_link;
    int count = tls_114cc[db->field_14 >> 2].count;
    if (count != tls_114cc[da->field_14 >> 2].count)
        return 0;
    if (chain.elementSize * count < chain.minSize)
        return 0;
    if (db == da)
        return 1;
    long offA, offB;
    if (!PpSsaIsMemLeaf(da, &offA))
        return 0;
    if (!PpSsaIsMemLeaf(db, &offB))
        return 0;
    if (MscIsFloatOrVectorConstant(da, 0) && MscIsFloatOrVectorConstant(db, 0))
        return 0;
    if (!PpSsaAreMemsCompatible(da, db, chain.minSize))
        return 0;
    return offset == offA - offB;
}
