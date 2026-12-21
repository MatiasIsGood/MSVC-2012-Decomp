#include "symtab.h"
char *getmem(unsigned, unsigned);

// @ 0x1005fcb0 forced 0,1,3,4,10,8,9,2/5,6,7; reg sym eax; reg entry edx; reg this ebx; reg previous edi
FESYMMAP::MapEntry *FESYMMAP::GetEntry(tagSYMBOL *sym, bool insert, bool remove)
{
    unsigned bucket = sym->hash & 0x3ff;
    MapEntry *entry = buckets[bucket];
    MapEntry *previous = 0;
    if (entry) {
        do {
            if (entry->sym == sym)
                break;
            previous = entry;
            entry = entry->next;
        } while (entry);
    }
    if (entry) {
        if (remove) {
            MapEntry *next = entry->next;
            if (!previous)
                buckets[bucket] = next;
            else
                previous->next = next;
        }
    } else if (insert) {
        entry = (MapEntry *)getmem(0, sizeof(MapEntry));
        entry->sym = sym;
        entry->next = buckets[bucket];
        buckets[bucket] = entry;
    }
    return entry;
}
