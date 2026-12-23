// build: ltcg
// Vectoriser: control dependence.
#include "vect.h"
#include "flowblocks.h"

bool __fastcall VECT_BranchSpansStmt(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// A loop's boundary record as stored in Tuple::field_3c.
struct VectLoopBoundary {
    char pad[0x28];
    tagBLOCK *field_28;
};

// A label/branch chain reached through a branch's source.
#pragma pack(push, 1)
struct VectBranchChain {
    char pad[0x37];
    Tuple *field_37;
};
#pragma pack(pop)

// Its body stands in tuple/instrblock.cpp. It is here because the linked caller keeps `target` in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// Likewise, from vect/branch.cpp.
struct SpanLoop {
    char pad[0x28];
    tagBLOCK *field_28;
};
struct SpanCond {
    char pad[0x2c];
    SpanLoop *field_2c;
};
__declspec(noinline) bool __fastcall VECT_BranchSpansStmt(tagBLOCK *branch, tagBLOCK *stmt, Tuple *t)
{
    int number = branch->number;
    if (number == stmt->number)
        return true;
    tagBLOCK *stop = ((SpanCond *)t->field_3c)->field_2c->field_28;
    tagBLOCK *p = stmt->next;
    while (p != stop) {
        if (p->number == number)
            return true;
        p = p->next;
    }
    return false;
}

// @ 0x101a3fa0 open 93% regalloc: edx now holds `target` over both calls; left: the original loads last->prev again at each use, this build once
bool __fastcall VECT_ControlDependenceDistributable(Tuple *t, tagBLOCK *target)
{
    VectInfo *info = (VectInfo *)t->field_3c;
    tagBLOCK *end = (*(VectLoopBoundary **)((char *)info + 0x2c))->field_28;
    tagBLOCK *p = (*(VectLoopBoundary **)((char *)info + 0x24))->field_28;
    while (p != end) {
        if (p->number >= target->number)
            return true;
        Tuple *last = p->last;
        if (last->prev->kind == 0x11) {
            VectBranchChain *chain = (VectBranchChain *)last->prev->src->field_24;
            if (VECT_BranchSpansStmt(Tuple::FindBlock(chain->field_37), target, t))
                return false;
        }
        if (last->prev->kind == 0x1f) {
            // The threaded list holds a boundary record with the next block at +0x28.
            p = ((VectLoopBoundary *)last->prev->next)->field_28;
        } else {
            p = p->next;
        }
    }
    return false;
}
