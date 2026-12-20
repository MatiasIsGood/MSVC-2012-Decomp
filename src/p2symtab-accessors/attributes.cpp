#include "symtab.h"
#include <intrin.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) FESYMMAP tls_858;

struct InlineSummary {
    char field_0[0xfc];
    unsigned field_fc : 8;
    unsigned alwaysPartial : 1;
};
struct FunctionSymbol : tagSYMBOL {
    char field_48[0x10];
    InlineSummary *summary;
};

// @ 0x100951b0 exact
bool SSGetEEAlwaysPartialInline(tagSYMBOL *sym)
{
    FunctionSymbol *func = (FunctionSymbol *)sym;
    if (CGnodes.value && !tls_dd00 && func->summary)
        return func->summary->alwaysPartial;
    return false;
}

// @ 0x1017f890 exact
bool SSSetEEAlwaysPartialInline(tagSYMBOL *sym, bool value)
{
    InlineSummary *summary = ((FunctionSymbol *)sym)->summary;
    if (CGnodes.value && !tls_dd00 && summary) {
        summary->alwaysPartial = value;
        return summary->alwaysPartial;
    }
    return false;
}

static __forceinline FESYMMAP::MapEntry *Lookup(FESYMMAP *map, tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        } while (entry);
    }
    return entry;
}

// @ 0x1005fc70 forced 0,1,3,4,5,6,2
tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    FESYMMAP *map = &tls_858;
    __assume(map != 0);
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// @ 0x100541b0 forced 0,1,3,4,2,5,6
unsigned SSGetPASIndex(tagSYMBOL *sym)
{
    tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
    __assume(tls != 0);
    FESYMMAP::MapEntry *entry = Lookup(&tls->symbols, sym);
    return entry ? entry->pasIndex : 0;
}

// @ 0x101562d0 forced 0,1,3,2
unsigned SSGetIsWpaNoConst(tagSYMBOL *sym)
{
    unsigned value = (sym->flags_40 >> 3) & 1;
    tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
    if (tls && tls->field_6e4)
        value |= tls_858.GetIsLocalWpaNoConst(sym);
    return value;
}

// This specialization only sets the flag.
// @ 0x101a8530 forced 0,1,3,4/2
unsigned SSSetIsWpaNoConst(tagSYMBOL *sym, unsigned)
{
    tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
    if (tls && tls->field_6e4)
        tls_858.SetIsLocalWpaNoConst(sym, 1);
    else
        sym->flags_40 |= 8;
    return 1;
}

// @ 0x101164b0 forced 0,1,2,4,5,6,3
unsigned short InterlockedSaturatedAdd16(volatile unsigned short *counter, unsigned short increment)
{
    unsigned short old;
    unsigned wide;
    unsigned sum;
    do {
        old = *counter;
        wide = old;
        if (wide >= 0xffffu)
            return old;
        sum = wide + increment;
        if (sum > 0xffffu)
            sum = 0xffffu;
    } while ((unsigned short)_InterlockedCompareExchange16((volatile short *)counter, (short)sum, old) != old);
    return (unsigned short)sum;
}
