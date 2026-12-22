// build: ltcg
// InsertGuardAfter and BGIAllocateUnsafeLocal (bgi.obj). The whole-program link knows that ShouldInsertGuard and
// SSGetBESym leave ecx (the symbol) alone, so the symbol stays in ecx over both calls, and that InsertGuardAfter does
// not read its second argument. ShouldInsertGuard below is the real body (bgi/analysis.cpp, 0x101c8df0); SSGetBESym
// stands in for 0x1005fc70 (p2symtab-accessors/attributes.cpp): like the original it only uses eax and edx.
#include "fleet/bgi_s028.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) BeSymMap tls_858;

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymEntry *entry = tls_858.buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

__declspec(noinline) int ShouldInsertGuard(tagSYMBOL *sym)
{
    tagSYMLIST *a = (tagSYMLIST *)tls_b960;
    tagSYMLIST *b = (tagSYMLIST *)tls_b964;
    if (sym == a->sym || sym == b->sym || sym == a->next->sym)
        return 0;
    return 1;
}

// Keep eight bytes free behind a local that ends less than eight bytes before the next multiple of 16. The __assume makes
// the size a value of its own, loaded before the offset.
// @ 0x101c7430 forced frame align pad
__declspec(noinline) void InsertGuardAfter(tagSYMBOL *sym, int)
{
    if (!ShouldInsertGuard(sym))
        return;
    int size = SSGetBESym(sym)->field_24;
    __assume(size >= 0);
    int end = sym->field_18 + size;
    unsigned pad = ((end + 15) & ~15) - end;
    if (pad >= 8)
        return;
    allotemp(8, 16);
}

// @ 0x101c4010 exact
void BGIAllocateUnsafeLocal(tagSYMBOL *sym)
{
    int size = SSGetBESym(sym)->sym->field_24;
    sym->flags |= 0x800;
    int align = 1 << (sym->field_40 >> 4);
    sym->field_18 = allotemp(size, align);
    InsertGuardAfter(sym, align);
}
