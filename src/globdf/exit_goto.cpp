#include "flowblocks.h"
#include "sym.h"
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagFUNC *tls_dccc;
void PogoTupCondToUncondBranch(Tuple *, int);
void GoptDeleteFlowArc(tagBLOCK *, tagBLOCK *, tagFUNC *, int);
unsigned long MapOpcode(unsigned long);

// @ 0x10155f50 forced 0,2,4,5,7,1,3/6
void GdfHandleExitGoto(Tuple *t, int taken)
{
    if (tls_1073c)
        PogoTupCondToUncondBranch(t, taken);
    tagBLOCK *from = ((tagBLOCK *)Tuple::FindNext(t, KIND_BLOCK)->field_28)->prev;
    tagBLOCK *discard = taken ? from->next : (tagBLOCK *)t->src->sym->label.target->field_28;
    GoptDeleteFlowArc(from, discard, tls_dccc, 1);
    Tuple::FreeList(t->condSetterList);
    t->condSetterList = 0;
    if (taken) {
        t->opcode = MapOpcode(0x547);
        Tuple::RemoveSrc(t, t->src->next);
        t->condition &= 0xe0;
    }
}
