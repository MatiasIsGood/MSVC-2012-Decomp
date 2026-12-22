// interf.obj: report which operands of a range of tuples partially interfere.
#include "internal.h"

int ItfPartialInterf(Tuple *t, Tuple *other);

// @ 0x101595f0 open 98% regalloc: the save of edi and the loop exit test are placed differently
void __fastcall ItfWithOperandInRange(Tuple *first, Tuple *last, Tuple *other,
                                      unsigned char *foundDst, unsigned char *foundSrc)
{
    Tuple *stop = last->next;
    unsigned char src = 0, dst = 0;
    Tuple *t = first;
    while (t != stop) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (!dst) {
                for (Tuple *def = t->dst; def; def = def->next) {
                    if (ItfPartialInterf(def, other)) {
                        dst = 1;
                        break;
                    }
                }
            }
            else if (src)
                break;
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
