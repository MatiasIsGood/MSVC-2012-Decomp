// Replacing the outgoing arcs of a block with the cases of a switch.
#include "fleet/flowblocks_t192.h"

void __fastcall FgDeleteArcBlks(tagBLOCK *, tagBLOCK *, tagFUNC *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);

// @ 0x101a6050 forced frame align on
void __fastcall FgCaseArcs(tagFUNC *func, tagBLOCK *block, Tuple *t)
{
    if (!t)
        return;
    FgDeleteArcBlks(block, (tagBLOCK *)((Tuple *)t->prev)->field_28, func);
    FgCaseArcs(func, block, t->next);
    FgAddArc(func, block, (tagBLOCK *)((Tuple *)t->prev)->field_28);
}
