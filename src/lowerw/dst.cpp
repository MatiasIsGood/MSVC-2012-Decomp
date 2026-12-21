// Destination lowering in lowerw.obj. Uses the copy-constructing TupleType of tuple.h so that a
// TupleType passed by value is placed on the stack, as in the original.
#include "tuple.h"

void __fastcall WvmLoStoreSym(Tuple *t);
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *func, Tuple *t, int flag);
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType type, unsigned char opcode, int flag, int zero);

// @ 0x100eb220 forced 0,2,3/1; frame align pad; reg opcode bl; reg t167 eax; reg s9 ecx; reg t esi
void __fastcall WvmLoDst(tagFUNC *func, Tuple *t)
{
    unsigned char opcode;
    switch (t->kind) {
    case 2:
        WvmLoStoreSym(t);
        break;
    default:
        opcode = WvmLoIndirAddr(func, t, 1);
        WvmMakeIndirLoadStore(t->type, opcode, ((unsigned)t->block >> 8) & 1, 0);
        break;
    }
}
