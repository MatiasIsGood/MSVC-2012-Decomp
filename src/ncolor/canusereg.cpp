// Whether a physical register can still be used at a start point: the start tuple must be an instruction,
// must not mention the symbol, must not be a no-load definition, and must not already use the register.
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

// @ 0x1005e8b0 open 90% frame: one short-circuit condition gives the original's registers and shared cold
// frame: zero block. Forcing `frame:align=pad` and `layout:0,1,2,3,4,6,5` reaches 107 of 109 bytes;
// frame: c2 here still leaves out the hot path's `xor eax, eax` before `inc eax`.
int __fastcall NColCanUsePhysregAtStartPoint(unsigned reg, tagSYM *sym, tagNCOLLIFETIME *life)
{
    unsigned char *state = tls_0 + 8;
    __assume(state != 0);                       // keeps the original's `add eax, 8`
    Tuple *t = ((TlsTupleState *)state)->tuples[reg];
    if (!(t->flags & 1) ||
        Tuple::FindSrcSym(t, life->field_4) ||
        NColIsNoLoadDef(life, reg) ||
        NColPhysregInOprList(t->src, reg, sym))
        return 0;
    return 1;
}
