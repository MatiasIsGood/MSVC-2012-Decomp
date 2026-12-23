// @ 0x10120440 open 76%
// build: /O2
// SSSetKey: set a symbol's key; moves its front-end map entry to the new bucket.
// The same body as the SetKey helper inlined in p2symtab/newlabel.cpp.

#include "symtab.h"

template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
class ValidateNoWorkerWrite;

extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> L2Key;
extern __declspec(thread) char tls_5924[0x70];
extern __declspec(thread) FESYMMAP tls_858;
char *getmem(unsigned, unsigned);

// GetEntry and TransferEntry, reproduced from p2symtab so LTCG can inline them.
__forceinline FESYMMAP::MapEntry *FESYMMAP::GetEntry(tagSYMBOL *sym, bool insert, bool remove)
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

__forceinline int FESYMMAP::TransferEntry(tagSYMBOL *sym, unsigned long hash)
{
    unsigned from = sym->hash & 0x3ff;
    unsigned to = hash & 0x3ff;
    bool moves = from != to;
    int found = 0;
    MapEntry *entry = GetEntry(sym, false, moves);
    if (entry) {
        if (moves) {
            entry->next = buckets[to];
            buckets[to] = entry;
        }
        found = 1;
    }
    return found;
}

unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->hash != key) {
        if (sym->hash && key && sym != (tagSYMBOL *)&tls_5924) {
            tls_858.TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->initializer)
                sym->initializer->value = key;
            if (!Ltcg.value || key < L2Key.value)
                *(unsigned char *)((char *)sym + 0x36) &= ~0x10;
        }
        sym->hash = key;
    }
    return key;
}
