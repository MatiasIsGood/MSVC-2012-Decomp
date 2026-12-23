// build: /Ob1 /EHs-c-
// @ 0x1008c490 open 84%
// RefCounting::PropagateRefLifetimeLeaf from refcounting.obj: propagate a ref
// lifetime between two tuples whose kinds are in the {1,2,3} mask.
#include "tuple.h"
#include "pool.h"
#include <map>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char field_0[8];
    unsigned char kind;   // 0x08
    char field_9[11];
    int lifetime;         // 0x14
    char field_18[0x19];
    unsigned char field_31; // 0x31
};

struct RefLifetimeInfo {
    char field_0[16];
    bool field_10;        // 0x10
    char field_11[3];
    bool field_14;        // 0x14
    char field_15[3];
    bool field_18;        // 0x18
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

int __fastcall CmpLeafs(Tuple *, Tuple *);
void __fastcall SetManagedInfoFromTuple(Tuple *, Tuple *);

class RefCounting {
    LifetimeMap lifetimes;
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
};

static __forceinline unsigned KindMask(unsigned char kind)
{
    unsigned mask = (1u << kind) & 0xe;
    __assume(mask <= 0xe);
    return mask;
}

static __forceinline bool HasLifetime(Tuple *p)
{
    return KindMask(p->kind) && p->sym->kind != 2 && p->sym->lifetime;
}

void RefCounting::PropagateRefLifetimeLeaf(Tuple *a, Tuple *b, Tuple *)
{
    if (HasLifetime(a)) {
        int la = a->sym->lifetime;
        _ReadWriteBarrier(); // The second kind test guards a fresh lifetime load.
        signed char kb = (signed char)b->kind;
        unsigned tb = KindMask(kb);
        int lb = tb ? b->sym->lifetime : 0;
        if (la != lb) {
            RefLifetimeInfo *info = lifetimes[KindMask((unsigned char)a->kind) ? a->sym->lifetime : 0];
            if (CmpLeafs(a, *(Tuple **)info) != 0) {
                lifetimes[KindMask((unsigned char)a->kind) ? a->sym->lifetime : 0]->field_18 = 1;
                a->sym->field_31 |= 2;
            }
        }
    }
    SetManagedInfoFromTuple(a, b);
}
