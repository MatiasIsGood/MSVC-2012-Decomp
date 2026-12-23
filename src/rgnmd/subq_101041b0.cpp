// Lower the remaining exception-handling tuples of the functions between two limits.
#include "flowblocks.h"

extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

void __fastcall RgnMdHandleFuncletIssues(tagSYM *region);

struct tagSYMBOL {
    tagFUNC *next;                  // 0x00
};

struct FuncExtra {
    char pad_0[0x2c];
    tagSYM *region;                 // 0x2c
};

// @ 0x101041b0 open 13% partial: only the function walk entry and the tuple loop head are reproduced; the 0x548/0x549/0x577 handling lives mostly in the original's cold area, which is not reconstructed
void __fastcall RgnMdLowerRemainingEH(tagFUNC *func, tagFUNC *last)
{
    while (func != last) {
        RgnMdHandleFuncletIssues(((FuncExtra *)func)->region);
        tagSYM *region = ((FuncExtra *)func)->region;
        if (*(int *)((char *)region + 0xc) != 0 || *(int *)((char *)region + 4) == 8)
            break;

        Tuple *end = func->graph->last->last;
        for (Tuple *t = func->graph->first->marker->next; t != end; ) {
            Tuple *next = t->next;
            if (t->opcode == 0x548) {
                if (t->line != 0) {
                    tls_dcbc = t->line;
                    tls_dcb0 = t->line + *(int *)((char *)func + 0x48);
                }
            }
            t = next;
        }
        func = (tagFUNC *)func->symbol->next;
    }
}
