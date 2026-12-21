#include "symtab.h"
extern __declspec(thread) FESYMMAP tls_858;

// @ 0x1010e5e0 forced 0,1,2,3,5,6,7,8,4; reg t187 edx; reg entry eax; reg extra ecx
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *sym)
{
    unsigned result = (sym->flags_40 >> 2) & 1;
    tagTLS8 *state = (tagTLS8 *)(tls_0 + 8);
    if (state && state->field_6e4) {
        unsigned extra = 0;
        FESYMMAP::MapEntry *entry = tls_858.buckets[sym->hash & 0x3ff];
        if (entry) {
            do {
                if (entry->sym == sym)
                    break;
                entry = entry->next;
            } while (entry);
        }
        if (entry)
            extra = entry->field_10_0;
        result |= extra;
    }
    return result;
}
