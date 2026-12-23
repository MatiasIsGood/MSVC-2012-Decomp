#include "bottomup.h"
#include <symtab.h>
#include <stddef.h>
struct tagCALLGRAPHNODE;
class MTDependencyGraph { public: char field_0[8]; unsigned char field_8; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) FESYMMAP tls_858;
struct FunctionInfo {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x48];
    BottomUpInformation bottomUp;
};

static __forceinline FESYMMAP::MapEntry *Lookup(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = tls_858.buckets[sym->hash & 0x3ff];
    if (!entry)
        return 0;
    do {
        if (entry->sym == sym)
            break;
        entry = entry->next;
    } while (entry);
    return entry;
}

// @ 0x1010ae90 open 82% regalloc: spill k0 frees edx for the TLS base; the bit is now shifted out as in the original, but its variable brings an ebp frame the original does not have
bool BottomUpInformation::CanReadRealValue()
{
    if (!CGnodes.value || tls_dd00)
        return false;
    FunctionInfo *info = (FunctionInfo *)((char *)this - offsetof(FunctionInfo, bottomUp));
    tagSYMBOL *sym = info->symbol;
    tagTLS8 *state = (tagTLS8 *)(tls_0 + 8);
    if (!state || !state->field_6e4 ||
        (g_MTDependencyGraph.value->field_8 && (tls_dd24->flags & 0x400000)))
        return true;
    FESYMMAP::MapEntry *entry = Lookup(sym);
    int safe = 0;
    if (entry)
        safe = entry->isBottomUpSafe;
    if (safe)
        return true;
    return false;
}
