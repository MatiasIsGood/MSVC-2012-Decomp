// Deriving the direction and step of an induction variable.
#include "tuple.h"

struct tagLOOP;
struct IntConst { char pad_0[0x28]; __int64 value; };
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);

// @ 0x1015af40 forced 0,1,2,3,5,6,7,9,10,11,12,13,15,8,4,14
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
                value = -value;
            direction = value <= 0 ? 0 : 1;
            stepValue = value >= 0 ? 0 : 1;
        }
    }
    *dir = direction;
    *step = stepValue;
    *out = result;
}
