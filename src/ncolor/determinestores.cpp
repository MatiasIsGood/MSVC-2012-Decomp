// Mark definitions whose values have to be stored before a reload.
// A block that needs the value on entry propagates that requirement
// to its predecessors, stopping at the last definition on each path.
#include <string.h>
#include "tuple.h"
#include "accessors.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    int field_c;
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char pad_18[8];
    tagBV *stores;
    char pad_24[0x28];
    unsigned flags;
};
enum { AT_START = 1, BEFORE = 2, RECALC = 4 };

struct Arc {
    Arc *next;
    char pad_4[8];
    tagBLOCK *to;
};
struct tagBLOCK {
    char pad_0[0xc];
    Arc *successors;
    char pad_10[0xa8];
    unsigned number;
};
struct StoreInfo {
    unsigned firstDef;
    unsigned lastDef;
    char pad_8[3];
    unsigned char onExit;
    char field_c;
    unsigned char onEntry;
    char pad_e[2];
};

struct StoreThread {
    char pad_0[0xdcf4];
    int optimize;
    char pad_dcf8[0xf64c - 0xdcf8];
    tagBLOCK **blocks;
    unsigned *blockOf;
    char pad_f654[0x38];
    StoreInfo *info;
};
extern __declspec(thread) StoreThread tls_0;

void SbvSetBit(tagBV *, unsigned long);

CHECKED_READ(firstDef)
CHECKED_READ(lastDef)

// @ 0x10189e50 open 97% regalloc: with the block counts and register order forced all is equal but where the block information pointer and the start position are copied to other registers
void NColDetermineStores(tagNCOLLIFETIME *life)
{
    tagNCOLTUPRGN *range = life->ranges;
    unsigned first = tls_0.blockOf[range->start];
    while (range->next)
        range = range->next;
    unsigned last = tls_0.blockOf[range->end];
    tagBV *stores = life->stores;

    if (first == last) {
        for (tagNCOLREGION *r = life->regions; r; r = r->next) {
            for (tagNCOLLOAD *l = r->loads; l; l = l->next) {
                if (l->flags & RECALC)
                    continue;
                tagNCOLTUPNUMLIST *d = life->defs;
                unsigned pos = l->position;
                if (d) {
                    for (;;) {
                        tagNCOLTUPNUMLIST *next = d->next;
                        if (!next || next->position >= pos)
                            break;
                        d = next;
                    }
                    SbvSetBit(stores, d->position);
                }
            }
        }
        return;
    }
    if (!tls_0.optimize || FWvmSafe) {
        for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next)
            SbvSetBit(stores, d->position);
        return;
    }
    memset(&tls_0.info[first], 0, (last - first + 1) * sizeof(StoreInfo));
    for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next) {
        unsigned pos = d->position;
        unsigned defBlock = tls_0.blockOf[pos];
        if (!tls_0.info[defBlock].firstDef)
            tls_0.info[defBlock].firstDef = pos;
        tls_0.info[defBlock].lastDef = pos;
    }
    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        for (tagNCOLLOAD *l = r->loads; l; l = l->next) {
            if (l->flags & RECALC)
                continue;
            unsigned pos = l->position;
            unsigned block = tls_0.blockOf[pos];
            if (l->flags & AT_START)
                ++pos;
            else if (l->flags & BEFORE)
                --pos;
            if (!Read_firstDef(&tls_0.info[block]) || Read_firstDef(&tls_0.info[block]) >= pos) {
                tls_0.info[block].onEntry = 1;
            } else {
                StoreInfo *info = tls_0.info;
                if (info[block].firstDef == Read_lastDef(&info[block])) {
                    SbvSetBit(stores, Read_lastDef(&info[block]));
                } else {
                    tagNCOLTUPNUMLIST *d = life->defs;
                    unsigned start = info[block].firstDef;
                    while (d) {
                        tagNCOLTUPNUMLIST *next = d->next;
                        if (d->position >= start && d->position < pos && (!next || next->position >= pos))
                            break;
                        d = next;
                    }
                    SbvSetBit(stores, d->position);
                }
            }
        }
    }

    // Block numbers start at one. Only a new entry demand needs another pass.
    int changed;
    do {
        changed = 0;
        for (unsigned b = last; b >= first; --b) {
            if (tls_0.info[b].onExit)
                continue;
            for (Arc *arc = tls_0.blocks[b]->successors; arc; arc = arc->next) {
                unsigned succ = arc->to->number;
                if (succ <= last && succ >= first && tls_0.info[succ].onEntry) {
                    tls_0.info[b].onExit = 1;
                    if (!tls_0.info[b].onEntry && !tls_0.info[b].firstDef) {
                        tls_0.info[b].onEntry = 1;
                        changed = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);
    for (unsigned b = last; b >= first; --b)
        if (tls_0.info[b].lastDef && tls_0.info[b].onExit)
            SbvSetBit(stores, tls_0.info[b].lastDef);
}
