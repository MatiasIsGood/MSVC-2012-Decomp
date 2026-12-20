// build: ltcg /Ob1
#include "flowblocks.h"

// The linked caller omits Remove's unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x100a8b70 forced 0,1,2,6,7,3,5,4~; shrinkwrap off
void WrnRemoveWarnPragmas(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        switch ((unsigned)t->opcode) {
        case 0x52b:
        case 0x5a3:
        case 0x5a4:
        case 0x5a7:
        case 0x5a8:
            Tuple::Remove(t, 0);
        }
    }
}

// Keep the transfer test visible so LTCG can preserve ecx across it.
Tuple *FgIsTransferTarget(Tuple *t, Tuple *target)
{
    unsigned kind = t->kind - 0x11;
    if (!kind) {
        Tuple *src = t->src;
        if (src->kind == 4)
            return src->field_24 == target->field_2c ? t : 0;
        return 0;
    }
    if (kind == 2) {
        if (t->condSetterList == target)
            return t;
        for (Tuple *p = ((Tuple *)t->field_40)->next; p; p = p->next)
            if (p->prev == target)
                return p;
    }
    return 0;
}

struct tagGRAPH;
struct tagGRAPHEDGE;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);

// @ 0x101ab8d0 forced 0,1,2,3,4,6,7,8,9,5
void WrnRemoveFalseWVMFlow(tagFUNC *func, Tuple *target)
{
    tagBLOCK *block = (tagBLOCK *)target->field_28;
    tagARC *next;
    for (tagARC *arc = block->incoming; arc; arc = next) {
        next = arc->nextIn;
        Tuple *transfer = arc->source->last->prev;
        if (transfer && FgIsTransferTarget(transfer, target) &&
            (transfer->opcode == 0x54d || transfer->opcode == 0x551))
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
    }
}
