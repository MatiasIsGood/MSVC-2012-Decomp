#include "symtab.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
extern __declspec(thread) FESYMMAP tls_858;
void SymChangeAlignment(tagSYM *, unsigned char);

// @ 0x10116fe0 open 89% regalloc: hash in edx instead of eax and TLS offset folded into the bucket load
void SsrChangeAlignment(tagSYMBOL *sym, unsigned char logAlignment)
{
    sym->alignmentLog2 = logAlignment;
    FESYMMAP *map = &tls_858;
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    tagSYM *be = entry ? entry->beSym : 0;
    if (be)
        SymChangeAlignment(be->base, sym->alignmentLog2 + 1);
}
