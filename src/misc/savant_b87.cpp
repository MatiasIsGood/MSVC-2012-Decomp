// c2 17.00.61030: register collection for interprocedural summaries, the
// transitive reference closure of the linker's symbol tables, and the
// store-forwarding stall fix on back arcs.
#include "tuple.h"

// The flow graph. Only the fields these functions read are named.
struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    void *incoming;             // 0x08
    void *outgoing;             // 0x0c
    char field_10[0xc];         // 0x10
    Tuple *marker;              // 0x1c  the block's first tuple
    Tuple *last;                // 0x20
    char field_24[0x88];        // 0x24
    tagLOOP *loop;              // 0xac
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    tagFLOWGRAPH *graph;        // 0x08
};

// --- misc.obj: MscCollectUsedRegs ---

enum tagMEMPOOL { RegPool = 5 };

// A sparse bit vector: a sorted chain of 64-bit chunks, and the pool it came from.
struct BvNode {
    unsigned base;              // +0   the 64-bit chunk this node describes
    unsigned lo;                // +4
    unsigned hi;                // +8
    BvNode *next;               // +0xc
};
struct tagBV {
    BvNode *head;               // +0
    unsigned char pool;         // +4
};

struct RegisterInfo {
    char field_0[0x20];
    unsigned long number;       // +0x20
};
struct tagSYM {
    char field_0[12];
    RegisterInfo *reg;          // +0xc  the register itself
};

extern unsigned BIT_masks[];
extern unsigned g_100013b4[];

tagBV *BvAllocPbv(tagMEMPOOL);
BvNode *SbvAlloc(tagBV *);
void SbvOr(tagBV *, tagBV *);

// The node of bv that holds bit, made (and linked in order) when it is missing.
static __forceinline BvNode *GetOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned first = bit & ~0x3f;
    BvNode **link = &bv->head;
    BvNode *node = *link;
    while (node) {
        if (node->base >= first) {
            if (node->base == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->base = first;
    node->next = *link;
    *link = node;
    return node;
}
