// Deriving the direction and step of an induction variable.
#include "tuple.h"

struct tagLOOP;
struct IntConst { char pad_0[0x28]; __int64 value; };
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);

// @ 0x1015af40 open 98% layout: the two signed comparisons branch in a different order after negation. The original returns through separate cold blocks
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step,
                                         Tuple **out, Tuple *a, Tuple *b, tagLOOP *loop)
{
    unsigned char direction = 1;
    unsigned char stepValue = 1;
    Tuple *result = 0;
    if (a && LoptIsRegionConstant(a)) {
        result = LoptCalcRegionConstantValue(a, loop);
        if (result->kind == 7) {
            __int64 value = ((IntConst *)result)->value;
            if (b->opcode == 0x52d)
                value = (__int64)(0ui64 - (unsigned __int64)value);
            direction = value > 0;
            stepValue = value < 0;
        }
    }
    *dir = direction;
    *step = stepValue;
    *out = result;
}
