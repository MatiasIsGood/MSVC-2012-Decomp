// build: ltcg
// The alignment test leaves n in ecx for the constant construction.
#include "tuple.h"

__declspec(noinline) int WvmIsUnaligned(TupleType type, int n)
{
    int size = type.bits & 0xfff;
    return (size << 3) > (n << 3) && n > 0 && (n <= 2 || n == 4);
}
Tuple * __fastcall WvmMakeUnary(unsigned long opcode, TupleType type, Tuple *src);
extern TupleType g_103fa118;
extern TupleType g_103fa10c;

// @ 0x10183110 forced 0,2,1; frame align pad
void __fastcall WvmMakeUnaligned(TupleType type, int n)
{
    if (!WvmIsUnaligned(type, n))
        return;
    Tuple *c = Tuple::MakeIntConst(g_103fa118, n);
    WvmMakeUnary(0x6ab, g_103fa10c, c);
}
