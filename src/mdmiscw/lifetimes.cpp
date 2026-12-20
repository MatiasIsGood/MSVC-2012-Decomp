// Lifetime tracking in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

// The compiler state consulted while renaming lifetimes.  The thread-local at
// offset 0x11534 holds a pointer to the table whose block list starts at +0x10.
struct RenameStateTable {
    char field_0[0x10];
    void *head_10;
};
extern __declspec(thread) RenameStateTable *tls_11534;

// @ 0x101f7900 forced 0,1,2,6,7,8,9,3,4,5,10,11,12
void WvmIdentifyLifetimes(tagFUNC *func)
{
    void *p = *(void **)((char *)func + 8);
    void *blocks = *(void **)((char *)p + 4);
    for (void *s = *(void **)((char *)blocks + 0x20); s; s = *(void **)((char *)s + 0x18)) {
        if (*(unsigned char *)((char *)s + 0xd) & 1) {
            tagSYM *c = *(tagSYM **)((char *)s + 0x34);
            if (c && c->kind == 2)
                WvmCheckForLifeDef((Tuple *)c, (Tuple *)s);
        } else if (*(unsigned char *)((char *)s + 0xc) == 0x17) {
            for (void *d = *(void **)((char *)s + 0x2c); d; d = *(void **)((char *)d + 4))
                WvmCheckForLifeDef((Tuple *)d, (Tuple *)s);
        }
    }
}

// @ 0x101f8560 exact
void WvmRenameLifetimes(tagFUNC *func)
{
    RenameStateTable *state = tls_11534;
    for (void *b = state->head_10; b; b = *(void **)b) {
        for (unsigned char *e = (unsigned char *)b + 0xc;
             e < *(unsigned char **)((char *)b + 4); e += 0x64) {
            if (e[8] == 0x10)
                continue;
            *(int *)(e + 0x38) = 0;
        }
    }
    WvmIdentifyLifetimes(func);
    tagSYM **syms = WvmCreateLifetimeSyms(func);
    WvmReplaceSyms(func, syms);
}

// @ 0x101f9450 exact
tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *list, Tuple *t)
{
    tagSYM *sym = (tagSYM *)t;
    void *mid;
    if (sym->kind != 0x17)
        mid = *(void **)((char *)sym->undo_list + 0x24);
    else
        mid = list;
    tagWVMUNDOINFO *u = *(tagWVMUNDOINFO **)((char *)mid + 0x38);
    if (u) {
        do {
            if (*(tagSYM **)((char *)u + 8) == sym)
                return u;
            u = *(tagWVMUNDOINFO **)u;
        } while (u);
    }
    return 0;
}

// @ 0x101f7a50 open regalloc: the original keeps abits in ecx and bbits in eax; compiler swaps them
int WvmIsMBSpecialOverlap(tagSYM *a, tagSYM *b)
{
    if (a == b)
        return 0;
    unsigned abits = *(unsigned *)a;
    unsigned bbits = *(unsigned *)b;
    unsigned akind = (abits >> 12) & 0x1f;
    if (!(akind == 6 || akind == 7 ||
          ((bbits >> 12) & 0x1f) == 6 || ((bbits >> 12) & 0x1f) == 7))
        return 0;
    if (((abits ^ bbits) & 0xfff) != 0)
        return 0;
    return *(unsigned *)((char *)a + 0x28) == *(unsigned *)((char *)b + 0x28);
}
