// @ 0x1008c490 open 82% regalloc: original keeps this in a stack slot and kind in ch and reloads sym->lifetime after the symbol-kind test; ours keeps this in ebx and kind in cl
// RefCounting::PropagateRefLifetimeLeaf: carries a leaf's lifetime into the lifetime map,
// and marks the leaf when its lifetime disagrees with the other operand's.
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;
    char field_18[0x19];
    unsigned char flags_31;
};

struct RefLifetimeInfo {
    Tuple *operand;                 // 0x00
    char field_4[0x10];
    void *states;                   // 0x14
    bool notMerged;                 // 0x18
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template <> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class RefCounting {
    LifetimeMap lifetimes;
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
};

void __fastcall SetManagedInfoFromTuple(Tuple *, Tuple *);
int __fastcall CmpLeafs(Tuple *, Tuple *);

// Returning the mask from a local keeps the full-width `and eax, imm` instead of `test al, imm`.
__forceinline int LifetimeMask(Tuple *t)
{
    int mask = (1u << t->kind) & 0xe;
    if (!mask)
        return 0;
    return mask;
}

__forceinline int lifetimeOf(Tuple *t)
{
    return LifetimeMask(t) ? t->sym->lifetime : 0;
}

__forceinline bool hasLifetime(Tuple *t)
{
    return LifetimeMask(t) && t->sym->kind != 2 && t->sym->lifetime;
}

void RefCounting::PropagateRefLifetimeLeaf(Tuple *a, Tuple *b, Tuple *)
{
    if (!hasLifetime(a))
        return;
    if (lifetimeOf(a) == lifetimeOf(b)) {
        SetManagedInfoFromTuple(a, b);
        return;
    }
    if (CmpLeafs(a, lifetimes[lifetimeOf(a)]->operand))
        a->sym->flags_31 |= 2;
    else
        lifetimes[lifetimeOf(a)]->notMerged = true;
}
