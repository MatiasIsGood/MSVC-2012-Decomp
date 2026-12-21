// Colouring locals and inserting checks in control-flow graphs.
#include "fleet/bgi_s029.h"

// @ 0x101c5810 open regalloc: the original keeps fn in ebx, the end tuple in edi, and the iteration tuple in edx with a single [ebp-4] slot; the build needs two ebp slots and keeps fn in ebx but uses esi/edi differently
int __fastcall CFGInsertChecks(tagFUNC *fn)
{
    tagFUNC *saved = fn;
    Tuple *p = *(Tuple **)((char *)fn + 8);
    Tuple *first = *(Tuple **)((char *)p + 4);
    Tuple *end = *(Tuple **)((char *)first + 0x20);
    p = *(Tuple **)((char *)p);
    p = *(Tuple **)((char *)p + 0x1c);
    Tuple *cur = *(Tuple **)((char *)p + 4);
    int found = 0;
    while (cur != end) {
        Tuple *next = *(Tuple **)((char *)cur + 4);
        if (*(unsigned char *)((char *)cur + 0xd) & 1) {
            if (*(unsigned *)((char *)cur + 8) == 0x528) {
                found = 1;
                if (!IsInstructionList(fn, cur) && *(unsigned *)((char *)cur + 8) == 0x545)
                    AnalyzeCall(fn, cur);
            }
        }
        cur = next;
    }
    return found;
}
