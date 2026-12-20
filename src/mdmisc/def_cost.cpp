#include "tuple.h"
struct ThreadState {
    char field_0[0xdd00];
    int fastCost;
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) int tls_dd08;
unsigned MdmOprEncodeCost(Tuple *);

// @ 0x1019bc00 forced 0,1,7,9,3,14,2~,11,12,8,10/4,5,6,13; speed off
unsigned MdmDefCost(Tuple *t)
{
    if (t->opcode != 0x114) {
        Tuple *src = t->src;
        if (src->kind == 7) {
            ThreadState *state = &tls_8;
            __assume(state != 0);
            if (state->fastCost)
                return 1;
            if (*(__int64 *)&src->field_28 == 0)
                return 2;
            return ((unsigned short)t->type.bits & 0xfff) + 1;
        }
        if ((1u << src->kind) & 0x18)
            return tls_dd08 ? 1 : 9;
        if (tls_dd08)
            return 1;
        return MdmOprEncodeCost(src) + 2;
    }
    if (tls_dd08)
        return 1;
    return MdmOprEncodeCost(t->src) + 2;
}
