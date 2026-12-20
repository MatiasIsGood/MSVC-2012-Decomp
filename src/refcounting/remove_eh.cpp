// build: ltcg
#include "ref_analysis.h"
struct tagGRAPH;
struct tagGRAPHEDGE;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
class RefCounting {
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
};

// As in removerefinstr_ltcg.cpp, the link sees the unused second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    t->next->prev = prev;
    Free(t);
}

// @ 0x1008d5e0 open 95% other: the assignment-skip loop hoists 0x510 into eax instead of comparing an immediate.
void RefCounting::RemoveEHFromRefInstr(tagFUNC *func, Tuple *instr)
{
    Tuple *next = instr->next;
    while (next->opcode == 0x510)
        next = next->next;
    for (Tuple *t = instr->inlineList; t; t = t->next) {
        if (t->opcode == 0x54e || t->opcode == 0x54d) {
            Tuple *branch = next;
            if (next->kind == KIND_BLOCK) {
                tagBLOCK *target = (tagBLOCK *)t->src->sym->label.target->field_28;
                tagBLOCK *block = (tagBLOCK *)next->field_28;
                for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
                    if (arc->destination == target) {
                        GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
                        break;
                    }
                }
                branch = next->next;
            }
            next = branch->next;
            Tuple::Remove(branch, 0);
        }
    }
}
