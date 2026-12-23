// PGO inlining: partial-inline block marking, call-site pruning and the
// decisions that start them.
#include "fleet/pogoinline_s056.h"
#include <string.h>

#pragma pack(push, 1)

// The successor edges of a block, as the compiler keeps them: a chain of arcs
// through nextOut (+0), each pointing at its destination block (+0xc) and
// carrying a 64-bit count (+0x18).
struct tagARC {
    tagARC *nextOut;                                // +0
    tagARC *nextIn;                                 // +4
    tagBLOCK *source;                               // +8
    tagBLOCK *destination;                          // +0xc
    char field_10[8];
    __int64 count;                                  // +0x18
};

// What a block carries at +0x24: a probe pointer (+8) and a state word (+0x18).
struct BlockProbes {
    char pad0[8];
    struct Probe *field_8;                          // +8
    char pad_c[0xc];
    int field_18;                                   // +0x18
};

struct Probe {
    char pad0[8];
    unsigned field_8;                               // +8
    char pad_c[8];
    unsigned char field_14;                         // +0x14
};

// A call graph node as pogoinline reads it: the pogo id (+0), the edge list
// (+0xc), the PGD (+0x9e) and the flags (+0xfc).
struct CGNode {
    int id;                                         // +0
    char pad_4[8];
    struct tagCALLGRAPHEDGE *callees;               // +0xc
    char pad_10[0x8e];
    struct PGDView *pgd;                            // +0x9e
    char pad_a2[0x5a];
    unsigned flags;                                 // +0xfc
};

// One call graph edge: the call sites hang off it at +0x10.
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;                         // +0
    char pad_4[0xc];
    struct CallSite *callees;                       // +0x10
};

// One call site record: a count at +8 and the callee index at +0xc.
struct CallSite {
    CallSite *next;                                 // +0
    char pad_4[4];
    int field_8;                                    // +8
    unsigned short field_c;                         // +0xc
};

// The symbol fields pogoinline reads: the flags word (+0x3b) and the call
// graph node (+0x58).
struct SymbolFlags {
    unsigned low_0_14 : 15;
    unsigned partial : 1;                           // bit 15
};
struct SymbolView {
    char pad_0[0x3b];
    SymbolFlags field_3b;                           // +0x3b
    char pad_3f[0x19];
    unsigned field_58;                              // +0x58
};

// The PGD fields pogoinline reads: the data set slot (+0x10), the entry count
// (+0x18), the entry array (+0x38) and the arc count (+0x5c).
struct PGDView {
    char pad_0[0x10];
    int field_10;                                   // +0x10
    char pad_14[4];
    unsigned num_entries;                           // +0x18
    char pad_1c[0x1c];
    void *field_38;                                 // +0x38
    char pad_3c[0x20];
    int field_5c;                                   // +0x5c
};

// One callee record of the call graph: its symbol id at +4.
struct CallGraphCallee {
    int field_0;                                    // +0
    int id;                                         // +4
};

#pragma pack(pop)

extern "C" __declspec(dllimport) CGNode *__stdcall PogoDbReadCallGraphNode(CGNode *node);
extern "C" __declspec(dllimport) CallGraphCallee *__stdcall PogoDbReadCallGraphCallee(CallGraphCallee *callee, CGNode *node);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseCallGraph();

tagSYMBOL *__fastcall PogoCgMapPogoSymIdToSsr(unsigned long id);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *edge, unsigned id);
// The allocator takes the alignment first and the size second here.
extern char *__fastcall getmem(unsigned align, unsigned size);
void __fastcall PogoPrepComputeStaticLiveInstCG(tagCALLGRAPHNODE *node);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold;

// @ 0x10210c20 open 89% frame: the original keeps the stack 8-aligned (and esp, -8) and addresses its local from esp; here [ebp - 4]. Arc and block swap registers.
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *fg, tagBLOCK *b, __int64 a, int s, tagBV *bv, int *p)
{
    if (b->get_flags() & 1)
        return 1;
    b->set_flags(b->get_flags() | 1);
    tagARC *arc = (tagARC *)b->succ_list;
    while (arc) {
        if (b->succ_list && ((tagARC *)b->succ_list)->nextOut == 0) {
            // one successor only: follow it
        } else if (*(__int64 *)&b->weight_lo > a && arc->count <= a) {
            if (((BlockProbes *)b->field_24)->field_18 == 0
                && !FbvTestBit(b->succ_bv, arc->destination->field_b8)
                && !PogoInlineRmdrPathTooShort(fg, arc->destination, s)) {
                Probe *probe = ((BlockProbes *)b->field_24)->field_8;
                unsigned bit = probe->field_8 + probe->field_14 * 2;
                bit = bit + 1 + (arc->destination != b->next0 ? -1 : 0);
                SbvSetBit(bv, bit);
                arc = arc->nextOut;
                continue;
            }
        } else {
            arc = arc->nextOut;
            continue;
        }
        if (!PogoInlineMarkPtInlBlocks(fg, arc->destination, a, s, bv, p))
            return 0;
        arc = arc->nextOut;
    }
    *p |= (((BlockProbes *)b->field_24)->field_18 == 4);
    return 1;
}
