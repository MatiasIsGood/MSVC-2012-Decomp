// Return-instruction lowering in lowerw.obj.
#include "tuple.h"

extern __declspec(thread) unsigned char tls_0[0x13000];

Tuple *__fastcall sub_101813a0(unsigned long op, TupleType type, Tuple *, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);

// @ 0x10181960 open 80% frame: the original keeps ECX in ESI across the call and passes three stack arguments through a scratch slot; the build folds the frame
void __fastcall WvmMakeReturn(unsigned long opcode, TupleType type)
{
    unsigned char *state = tls_0 + 8;
    sub_101813a0(opcode, type, 0, 0, Tuple::InsertBefore, *(Tuple **)(state + 0x12430));
}
