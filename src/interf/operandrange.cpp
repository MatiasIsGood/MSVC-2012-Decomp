// interf.obj: report which operands of a range of tuples partially interfere.
#include "internal.h"

int ItfPartialInterf(Tuple *t, Tuple *other);

// @ 0x101595f0 forced 0,1,2,3,4,5,6,16,17,8,9,10,11,12,13,14,15,18,7,19; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void __fastcall ItfWithOperandInRange(Tuple *first, Tuple *last, Tuple *other,
                                      unsigned char *foundDst, unsigned char *foundSrc)
{
    unsigned char src = 0, dst = 0;
    Tuple *stop = last->next;
    Tuple *t = first;
    while (t != stop) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (dst && src)
                break;
            if (!dst) {
                for (Tuple *def = t->dst; def; def = def->next) {
                    if (ItfPartialInterf(def, other)) {
                        dst = 1;
                        break;
                    }
                }
            }
            if (!src) {
                for (Tuple *use = t->src; use; use = use->next) {
                    if (ItfPartialInterf(use, other)) {
                        src = 1;
                        break;
                    }
                }
            }
        }
        t = t->next;
    }
    *foundDst = dst;
    *foundSrc = src;
}
