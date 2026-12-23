// Canonicalise the exception-handling structure of a function.
#include "flowblocks.h"

struct FuncExtra {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // 0x08
};

// @ 0x1007c7d0 open 2% partial: only the first-block walk setup is reproduced; the EH canonicalisation is not
void __fastcall CxxEH_canons(tagFUNC *func, int flag)
{
    tagBLOCK *b = func->graph->first;
    Tuple *t = b->marker;
    int changed = 0;
    (void)flag;
    while (t) {
        if (t->kind == KIND_LABEL)
            changed++;
        t = t->next;
    }
}
