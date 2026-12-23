// @ 0x100fe1b0 open 71% regalloc: TLS block offset (tls_8 lands at 0x20 in this link, the original reads 0xdcf4 from offset 0), 0x18 vs 0xc frame, and the set-construction registers
// Sets the parent region's block set: builds the set of lexical blocks that
// belong to the region opened for `parent`, walking the block chain.
// build: ltcg /EHs-c-
#include "pool.h"
#include <set>

struct tagLOCBLK {
    short id;                        // 0x00
    char field_2[6];
    tagLOCBLK *next;                 // 0x08
};
struct tagREGIONLIST;
struct HandlerInfo;
struct tagREGION {
    int id;                          // 0x00
    int kind;                        // 0x04
    void *start;                     // 0x08
    tagREGIONLIST *children;         // 0x0c
    tagREGION *parent;               // 0x10
    unsigned attributes;             // 0x14
    char field_18[8];                // 0x18
    HandlerInfo *info;               // 0x20
    int field_24;                    // 0x24
    int field_28;                    // 0x28
    unsigned field_2c;               // 0x2c
    unsigned field_30;               // 0x30
    char field_34[0x10];             // 0x34
    unsigned flags;                  // 0x44
    char field_48[0x0c];             // 0x48
    std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > *locBlks; // 0x54
};
struct Graph;
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x20];
    tagREGION *root;
    tagREGIONLIST *regions;
    char field_34[0xb0];
    unsigned flags;
};
struct ThreadState {
    char pad_0[0xdcf4];
    int wvm;                                        // 0xdcf4
    char pad_dcf8[0x113f8 - 0xdcf8];
    void *rgnGraph;                                 // 0x113f8
    tagREGION *rgnCurrentParent;                    // 0x113fc
};
extern __declspec(thread) ThreadState tls_8;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

char *getmem(unsigned pool, unsigned size);

void RgnSetParentLocBlkSet(tagFUNC *func, tagLOCBLK *locBlk, short parent)
{
    typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlkSet;
    if (!locBlk)
        return;
    if (tls_8.wvm && !FWvmSafe.value)
        return;
    if (!(*(unsigned *)(*(char **)(*(char **)func + 8) + 0x394) & 0x1000))
        return;
    LocBlkSet *set = new (getmem(0, sizeof(LocBlkSet))) LocBlkSet;
    if (!set)
        return;
    tls_8.rgnCurrentParent->locBlks = set;
    tagLOCBLK *p = locBlk;
    while (p->id != parent)
        p = p->next;
    set->insert(p);
    for (p = p->next; p; p = p->next) {
        if (p->id >= parent) {
            set->insert(p);
            parent = p->id;
        }
    }
}
