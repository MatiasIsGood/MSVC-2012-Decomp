// Mark producers of the conditional branch's second source, recording a one-cycle dependence.
#include "tuple.h"
#include "sym.h"

struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8: producer
    tagDAGNODE *field_c;            // 0xc
    unsigned flags;                 // 0x10
    unsigned short stallCount;      // 0x14
};

struct tagDAGNODE {
    int field_0;
    tagDAGNODE *link;               // 4
    tagDAGEDGE *successors;         // 8
    char field_c[0x1c - 0xc];
    Tuple *atom;                    // 0x1c
    char field_20[0x20];
    unsigned char flags_40;         // 0x40
};

// @ 0x100e6fc0 open 97% layout: the kind-2 test stays in the hot loop and compares the destination kind against al instead of the immediate 2 at 0x102df803
void __fastcall SchmdFindCBranchDep(tagDAGNODE *, tagDAGNODE *second)
{
    tagDAGNODE *branch = second->link;
    unsigned opcode = branch->atom->opcode;
    if (opcode < 0xff || opcode > 0x102)
        return;

    for (tagDAGEDGE *edge = branch->successors; edge; edge = edge->next) {
        if (edge->flags & 1) {
            edge->node->flags_40 |= 2;
            continue;
        }
        if (!(edge->flags & 0x80000))
            continue;
        tagDAGNODE *producer = edge->node;
        if (!(producer->atom->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *src = branch->atom->src->next;
        for (Tuple *dst = producer->atom->dst; dst; dst = dst->next) {
            if ((src->kind == KIND_REG && dst->kind == KIND_REG && src->reg->field_c == dst->reg->field_c) ||
                (src->kind == 2 && dst->kind == 2 && src->sym->field_c == dst->sym->field_c)) {
                producer->flags_40 |= 2;
                edge->flags |= 1;
                edge->stallCount = 1;
                break;
            }
        }
    }
}
