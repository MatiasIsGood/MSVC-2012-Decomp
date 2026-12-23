// Construction of parameter comparison tables and maximum loop size analysis.
#include "fleet/tuple_s012.h"
#include "accessors.h"

CHECKED_READ(child1n)

struct tagFUNC;
extern int NoCodeGenPass;
extern void *__fastcall getmem(unsigned flags, unsigned bytes);

// The public symbol spells the array bound PAY0A@ (old compiler); cl 17.00 emits
// PAY09 for [10], so name the compiled symbol after its address.
#define InlNewParamCmpTable sub_101a2de0

#pragma pack(push, 1)
struct tagPARAMCMP {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    tagPARAMCMP (*child2)[10];
    tagPARAMCMP (*child1)[10];
    char rest[15];
};
#pragma pack(pop)

struct tagPARAMCMPLIST {
    char pad_0[0x14];
    unsigned short child2n;
    unsigned short child1n;
    tagPARAMCMP sample;
};

// @ 0x101a2de0 open 58% layout: whole body present; the profiled cold blocks that build the two children are placed away from the main loop
tagPARAMCMP (*__fastcall InlNewParamCmpTable(tagPARAMCMPLIST *list, unsigned short n))[10]
{
    unsigned flags = NoCodeGenPass ? 4 : 0x12;
    tagPARAMCMP (*out)[10] = (tagPARAMCMP (*)[10])getmem(flags, n * 0x1f);
    char *dst = (char *)out;
    const char *src = (const char *)&list->sample;
    unsigned short left = n;
    while (left) {
        unsigned long k;
        for (k = 0; k < 0x1f; ++k)
            dst[k] = src[k];
        tagPARAMCMP *e = (tagPARAMCMP *)dst;
        if (list->child2n) {
            e->child2 = InlNewParamCmpTable(list, list->child2n);
            e->f0 = list->child2n;
        }
        if (Read_child1n(list)) {
            e->child1 = InlNewParamCmpTable(list, Read_child1n(list));
            e->f4 = Read_child1n(list);
        }
        dst += 0x1f;
        --left;
    }
    return out;
}

struct LoopBlock {
    char field_0[4];
    LoopBlock *next;                // 0x04
    char field_8[5];
    unsigned char flags;            // 0x0d
};
struct LoopRange {
    char field_0[4];
    LoopBlock *first;
};
struct LoopNode {
    LoopNode *next;
    char field_4[0x18];
    LoopRange *range;               // 0x1c
    LoopBlock *end;                 // 0x20
};
struct LoopRegion {
    LoopRegion *next;
    char field_4[4];
    int field_8;
    char field_c[8];
    LoopNode *first;                // 0x14
    LoopNode **last;                // 0x18
};
struct tagFUNC {
    char field_0[0xc];
    LoopRegion *regions;
};
extern __declspec(thread) int tls_eb40;     // the largest loop that is still inlined

// The number of marked entries in the largest loop, or one more than the limit as soon as one is over it.
// @ 0x10084790 forced 0,12,13,15,16,1,2,3,7,4,5,6,8,9,10,11,14
unsigned char __fastcall InlGetMaxLoopSize(tagFUNC *f)
{
    unsigned char largest = 0;
    for (LoopRegion *region = f->regions; region; region = region->next) {
        if (region->field_8)
            continue;
        unsigned char size = 0;
        LoopNode *end = *region->last;
        for (LoopNode *node = region->first; node != end; node = node->next) {
            for (LoopBlock *block = node->range->first; block != node->end; block = block->next) {
                if (block->flags & 1) {
                    ++size;
                    if (size > tls_eb40)
                        return (unsigned char)(tls_eb40 + 1);
                }
            }
        }
        if (size > largest)
            largest = size;
    }
    return largest;
}
