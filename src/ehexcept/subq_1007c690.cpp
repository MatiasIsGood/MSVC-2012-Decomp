// @ 0x1007c690 open 1%
// ehexcept.obj: EhFreeOPPUSHSTATE - a push-state's funclet is gone: drop its users,
// renumber the EH states and clear the function's EH flag when nothing is left.
// The 2005 compiler has the same function (ehexcept.c), but the 17.00 build moved
// the state into thread-local structs, so the mapping is not finished here.
#include "tuple.h"

extern __declspec(thread) int tls_12428;     // 0x12428: Wvm in a low terminal state

void __fastcall EhFreeOPPUSHSTATE(Tuple *t)
{
    if (tls_12428 != 0)
        return;
    Tuple *e = (Tuple *)t->field_3c;
    if (e == 0)
        return;
}
