#include "symtab.h"
extern __declspec(thread) FESYMMAP tls_858;
char *getmem(unsigned, unsigned);

// @ 0x100ceb40 forced 0,1,2,3,5,7,9,8,4/6; reg t229 cl; reg t227 al
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *sym, unsigned value)
{
    tagTLS8 *state = (tagTLS8 *)(tls_0 + 8);
    if (state && state->field_6e4) {
        unsigned bucket = sym->hash & 0x3ff;
        FESYMMAP::MapEntry *entry = tls_858.buckets[bucket];
        if (entry) {
            do {
                if (entry->sym == sym)
                    break;
                entry = entry->next;
            } while (entry);
        }
        if (!entry) {
            entry = (FESYMMAP::MapEntry *)getmem(0, sizeof(*entry));
            entry->sym = sym;
            entry->next = tls_858.buckets[bucket];
            tls_858.buckets[bucket] = entry;
        }
        entry->field_10_0 = value;
    } else {
        sym->flags_40 ^= (sym->flags_40 ^ (value << 2)) & 4;
    }
    return value;
}
