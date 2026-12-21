// Unary-operation lowering in lowerw.obj.
#include "tuple.h"
struct LowerTls {
    char field_8[0x12430];
    Tuple *tail;
};
extern __declspec(thread) LowerTls tls_8;

// @ 0x100ebdf0 forced frame align pad
Tuple *__fastcall WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src)
{
    LowerTls *state = &tls_8;
    __assume(state != 0); // Materialize the state pointer at TLS offset 8.
    return Tuple::MakeUnaryNoDst(opcode, type, src, Tuple::InsertBefore, state->tail);
}
