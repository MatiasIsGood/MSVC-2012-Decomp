// build: ltcg /Ob1
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *end;
};
struct tagGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    unsigned field_0;
    tagSYMBOL *symbol;
    tagGRAPH *graph;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned field_8;
    tagSYM *info;
};
tagSYM *EntryHasReturnUDT(Tuple *);

// @ 0x10197720 open 78% frame: align pad adds no word; speed on recovers sete but duplicates the epilogue, and an unsigned char result gives sete/movzx at size
int WpaSymIsHiddenParam(tagFUNC *func, Tuple *, tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info->symbol;
    if (symbol && func->symbol == symbol)
        return 1;
    Tuple *entry = Tuple::FindNext(func->graph->first->first, 0x17);
    return EntryHasReturnUDT(entry) == sym->info;
}

// As in tuple/list_edits.cpp, LTCG drops the unused removal argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1018a640 forced 0,1,6,7,2,3,4,5; shrinkwrap off
void WpaRemoveNoiseTuples(tagFUNC *func)
{
    Tuple *next;
    Tuple *end = func->graph->last->end;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR) && t->kind == 0x16 &&
            (t->opcode == 0x598 || t->opcode == 0x599))
            Tuple::Remove(t, 0);
    }
}
