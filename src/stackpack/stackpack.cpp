// Stack slot coloring.
#include "stacklocals.h"
struct tagFUNC;
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));

struct StackModule {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) StackModule *tls_850;
extern __declspec(thread) int tls_dcdc;
extern __declspec(thread) int tls_b950;

class StackPack {
    int field_0;
    static void unallocHelper(void *, tagSYMBOL *);
    static void initSymbolForCleanStackAllocHelper(void *, tagSYMBOL *);
    void initSymbolForCleanStackAlloc(tagSYMBOL *);
    bool IsEquivClassReferenced(tagSYM *);
    void StkInitAllocation(tagFUNC *);
    void FreeLocals(tagFUNC *);
    void AllocateAutomatics(tagFUNC *);
    void StkAllocateLocals(tagFUNC *, int);
    void StkBuildFreshStack(tagFUNC *, int);
public:
    static int NeedFreshStack();
protected:
    void ComputeLocalLiveness(tagFUNC *);
    void ComputeLiveOnDef(tagFUNC *);
    void ColoringStackLocals(tagFUNC *);
    void PartitionSortedColors(tagFUNC *, int);
};

// @ 0x1005efa0 forced 0,3,1,2
void StackPack::unallocHelper(void *, tagSYMBOL *sym)
{
    if (sym->IsAutomatic())
        sym->flags &= ~0x800u;
}

// @ 0x10191ff0 exact
void StackPack::initSymbolForCleanStackAllocHelper(void *context, tagSYMBOL *sym)
{
    ((StackPack *)context)->initSymbolForCleanStackAlloc(sym);
}

// @ 0x1017c6d0 open inline: the original tail-calls StkInitAllocation without preserving its unused this pointer
void StackPack::FreeLocals(tagFUNC *func)
{
    field_0 = 0;
    walk_syms_with_context(1, this, initSymbolForCleanStackAllocHelper);
    StkInitAllocation(func);
}

// @ 0x1017c6a0 forced conv ?AllocateAutomatics@StackPack@@AAEXPAUtagFUNC@@@Z dead=1; conv ?StkAllocateLocals@StackPack@@AAEXPAUtagFUNC@@H@Z dead=0
void StackPack::StkBuildFreshStack(tagFUNC *func, int)
{
    FreeLocals(func);
    AllocateAutomatics(func);
    StkAllocateLocals(func, 0);
}

// @ 0x101a8c50 exact
void StackPack::ColoringStackLocals(tagFUNC *func)
{
    ComputeLocalLiveness(func);
    ComputeLiveOnDef(func);
}

// @ 0x10091fb0 open regalloc: forcing layout 0,1,4,3,2 leaves the TLS base in ecx and the result in edx instead of the reverse
int StackPack::NeedFreshStack()
{
    int needed = 0;
    if (tls_dcdc || ((tls_850->flags & 0x78000000) && tls_b950))
        needed = 1;
    return needed;
}

// @ 0x101aa530 forced 0,3,4,1,5,7,2,6
bool StackPack::IsEquivClassReferenced(tagSYM *sym)
{
    for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
        if (p->flags_a & 2)
            return true;
    return false;
}

// @ 0x101e62c0 open other: a two-pivot partition over a sorted color array with TLS state; not reproduced
void StackPack::PartitionSortedColors(tagFUNC *, int)
{
}
