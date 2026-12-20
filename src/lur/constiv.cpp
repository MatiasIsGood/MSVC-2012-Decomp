// Constant induction-variable queries of the loop unroller (lur.obj).
#include "lur.h"

union ConstIv {
    __int64 all;
    struct {
        unsigned int lo;
        unsigned int hi;
    } part;
};

// @ 0x10089d40 forced 0,2,3,1,4,5
__int64 __fastcall LurObtainConstIvInc(Tuple *t, Tuple **out)
{
    Tuple **result = out;
    Tuple *a = t->src;
    Tuple *b = a->next;
    if (a->kind == 7) {
        ConstIv v;
        v.part.lo = *(unsigned int *)&a->field_28;
        v.part.hi = *(unsigned int *)&a->field_2c;
        *result = a;
        return v.all;
    }
    if (b->kind == 7) {
        ConstIv v;
        v.part.lo = *(unsigned int *)&b->field_28;
        *result = b;
        v.part.hi = *(unsigned int *)&b->field_2c;
        return v.all;
    }
    return 0;
}
