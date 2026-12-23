// @ 0x100640c0 open 89% frame: ours has an ebp frame where the original uses none; block order differs around the volatilize branches
// MscVolatileCleanup: where only one side of a tuple is volatile, volatilize it (or drop the global-memory sym).
#include "tuple.h"

struct tagFUNCDATA {
    char pad[0x1c];
    Tuple *first;                   // +0x1c
};
struct tagFUNC {
    char pad[8];
    tagFUNCDATA *field_8;            // +8
};

int __fastcall HasVolatile(Tuple *);
int __fastcall HasVolatileDst(Tuple *);
int __fastcall HasVolatilePASDst(Tuple *);
int __fastcall HasVolatilePASSrc(Tuple *);
void __fastcall RemoveVolatilePASes(Tuple *, int);
void __fastcall Volatilize(Tuple *, int);

void __fastcall MscVolatileCleanup(tagFUNC *func)
{
    Tuple *t;
    Tuple *l;
    for (t = func->field_8->first; t != 0; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int dstVol = 0, srcVol = 0;
        for (l = t->dst; l != 0; l = l->next)
            if (HasVolatile(l) != 0) {
                dstVol = 1;
                break;
            }
        for (l = t->src; l != 0; l = l->next)
            if (HasVolatile(l) != 0) {
                srcVol = 1;
                break;
            }
        if (dstVol)
            srcVol = HasVolatilePASDst(t) ? 2 : (Volatilize(t, 0), 3);
        else if (srcVol) {
            if (HasVolatilePASSrc(t) == 0)
                Volatilize(t, 0);
            else if (HasVolatilePASSrc(t) != 0)
                srcVol = 2;
        }
        if (srcVol == 3)
            continue;
        for (l = t->src; l != 0; l = l->next)
            if (l->kind == KIND_PAS) {
                if (l->operandFlags & 0x100 && HasVolatileDst(t) == 0)
                    RemoveVolatilePASes(t, 1);
                break;
            }
        for (l = t->dst; l != 0; l = l->next)
            if (l->kind == KIND_PAS) {
                if (l->operandFlags & 0x100 && HasVolatile(t) == 0)
                    RemoveVolatilePASes(t, 0);
                break;
            }
    }
}
