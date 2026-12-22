// Whether a physical register can still be used at a start point: returns 0 if the start tuple
// is an instruction whose sources mention the symbol (or it is not a no-load definition) and
// already use the register; returns 1 otherwise.
#include "tuple.h"

struct tagNCOLLIFETIME {
    Tuple *first;                               // 0
    tagSYM *field_4;                            // 4
};

// The tuple-at-a-position table starts at TLS offset 0xf654: eight bytes of module data at the head
// of the block, then the table at +0xf64c from the state pointer.
struct TlsTupleState {
    char pad[0xf64c];
    Tuple **tuples;
};
extern __declspec(thread) unsigned char tls_0[0xf654];

int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned reg);
int NColPhysregInOprList(Tuple *list, unsigned reg, tagSYM *sym);

// @ 0x1005e8b0 forced 0,1,2,3,5,6,4; frame align pad
int __fastcall NColCanUsePhysregAtStartPoint(unsigned reg, tagSYM *sym, tagNCOLLIFETIME *life)
{
    unsigned char *state = tls_0 + 8;
    __assume(state != 0);                       // keeps the original's `add eax, 8`
    Tuple *t = ((TlsTupleState *)state)->tuples[reg];
    if ((t->flags & 1) &&
        (Tuple::FindSrcSym(t, life->field_4) || !NColIsNoLoadDef(life, reg)) &&
        NColPhysregInOprList(t->src, reg, sym))
        return 0;
    return 1;
}
