// build: ltcg
// Examines a function's tuple stream and counts its instructions into the call graph node.
#include "tuple.h"

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_00[0xcf];
    unsigned int instrCount_cf;  // 0xcf
    unsigned int numParams_d3;   // 0xd3
};
struct tagSYMBOL {
    char pad_00[0x34];
    unsigned char cls_34;        // 0x34
    char pad_35[6];
    unsigned int flags_3b;       // 0x3b
    char pad_3f[0x1d];
    unsigned int flags_5c;       // 0x5c
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char pad_00[0x37];
    Tuple *label_37;             // 0x37
};
#pragma pack(pop)

struct tagBLOCK {
    char pad_00[0x1c];
    Tuple *first;                // 0x1c
    Tuple *last;                 // 0x20
};
struct tagBLOCKLIST {
    tagBLOCK *head;              // 0x00
    tagBLOCK *tail;              // 0x04
};
struct tagFUNC {
    tagSYMBOL *sym;              // 0x00
    char pad_04[4];
    tagBLOCKLIST *blocks;        // 0x08
};

int __fastcall MscNumFormalParameters(tagSYMBOL *sym);

// The real body is in cg/build.cpp; the link knows the third argument is not read.
__declspec(noinline) unsigned __fastcall CgInstrCountAfterInlining(unsigned count, tagSYMBOL *, unsigned)
{
    return count;
}

// @ 0x10136640 open 94% layout: 0x547/0x528 branches and profiled block order differ; hot body otherwise matches instruction for instruction
void __fastcall CgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    node->numParams_d3 = MscNumFormalParameters(func->sym) + 1;

    unsigned int instrCount = 0;
    Tuple *end = func->blocks->tail->last;
    Tuple *next;
    for (Tuple *t = func->blocks->head->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;

        unsigned char kind = t->kind;
        bool skipCount = false;
        if (kind == 0x14) {
            skipCount = true;
        } else {
            unsigned long op = t->opcode;
            if (op == 0x547) {
                if (Tuple::HasBranchLabel(t)) {
                    Tuple *nxt = Tuple::FindNextLabelOrInstr(t);
                    if (nxt && nxt->kind == 0x14)
                        nxt = Tuple::FindNextLabelOrInstr(t);
                    if (nxt && nxt->kind == 0x1a && t->src->sym->label_37 == nxt)
                        skipCount = true;
                }
            } else if (op == 0x514) {
                skipCount = true;
            } else if (op == 0x528) {
                Tuple *nxt = Tuple::FindNextLabelOrInstr(t);
                if (nxt && nxt->kind == 0x11)
                    skipCount = true;
            } else if (op > 0x54c) {
                if (op <= 0x54e || op == 0x58d)
                    skipCount = true;
            }
        }
        if (!skipCount)
            instrCount++;

        if (kind == 0xe) {
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (callee && callee->cls_34 == 4 && (callee->flags_3b & 0x8000) && (callee->flags_5c & 0x2000))
                instrCount = CgInstrCountAfterInlining(instrCount, callee, 0);
        }
    }
    node->instrCount_cf = instrCount;
}
