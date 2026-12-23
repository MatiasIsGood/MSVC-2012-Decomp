// @ 0x101050b0 open 88% regalloc: the original keeps func in a local and fn2 in ebx across the loop; our block order and register choices for the exit-block walk differ
// RgnWalkRegionBoundaries: walk a function's tuple list, reporting region boundaries to two callbacks.
#include "tuple.h"

struct tagREGION {
    int id, kind;
    Tuple *start;
    int field_c;
    tagREGION *parent;
    char field_14[0x48];
    Tuple *first, *last;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;      // 0x1c
    Tuple *last;       // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *entry;   // 0
    tagBLOCK *exit;    // 4
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;   // 8
    char field_c[0x20];
    tagREGION *field_2c;   // 0x2c
};

tagREGION *GetRegion(Tuple *t);
void RgnWalkRegionPath(Tuple *t, tagREGION *from, tagREGION *to, void (*visit)(Tuple *, tagREGION *));
int RgnIs1ContainedBy2(tagREGION *a, tagREGION *b);

void __fastcall RgnWalkRegionBoundaries(tagFUNC *func, void (*fn2)(Tuple *, tagREGION *),
                                        void (*fn1)(Tuple *, tagREGION *),
                                        int a, int b, int c)
{
    tagREGION *region = 0;
    if (b)
        region = func->field_2c;
    Tuple *t = func->graph->entry->first;
    if (t) {
        do {
            if (t->flags & TUPLE_IS_INSTR) {
                if (t->region != region)
                    break;
            } else {
                if (c == 0) {
                    if (t->kind == KIND_LABEL || t->opcode == 0x59f)
                        continue;
                } else if (a) {
                    region = func->field_2c;
                    t = func->graph->entry->first;
                    continue;
                }
                if (!region) {
                    RgnWalkRegionPath(t, GetRegion(t), region, fn2);
                    region = GetRegion(t);
                }
            }
        } while ((t = t->next) != 0);
    }
    if (fn1) {
        Tuple *u = func->graph->exit->last;
        while (u && u->kind != 0x18)
            u = u->prev;
        if (u) {
            region = GetRegion(u);
            if (region->kind == 2) {
                for (region = region->parent; region && region != func->field_2c; region = region->parent) {
                    if (RgnIs1ContainedBy2(GetRegion(u), region))
                        break;
                    fn1(u, region);
                    if (region->kind != 2 && region->kind != 3 && region->kind != 7)
                        region = region->parent;
                }
            }
        }
    }
    if (!b) {
        if (region && region->kind != 2)
            return;
    }
    fn1(t, region);
}

