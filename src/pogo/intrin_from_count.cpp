// Walks the tuple chains kept for intrinsic branches and adds up their 64-bit counts.
#include "pogo_types.h"
#include "accessors.h"

CHECKED_READ(kind)

#define VALID_OP(op) ((op) != 0x54d && (op) > 0x5bb && (op) < 0x71d && \
                      (op) != 0x627 && (op) != 0x63f && (op) != 0x6ae && (op) != 0x6af)
#define IS_INTRIN(t) ((t)->kind == 0x11 && (t)->field_3c == 0 && VALID_OP((t)->opcode))

// @ 0x102049b0 open 86% regalloc: instructions match but the compiler keeps t in ecx and lays the blocks out differently
__int64 __fastcall PogoIntrinBranchFromCount(Tuple *arg1, Tuple *b, __int64 count)
{
    __int64 sum = 0;
    Tuple *p = arg1->src;
    while (p) {
        PogoBranch *t = (PogoBranch *)p->type.bits;
        unsigned char cl = Read_kind(t);
        if (!IS_INTRIN(t)) {
            if (cl == 0x11)
                sum += t->field_28->count;
            else
                sum += *t->field_20;
        } else {
            t = t->field_18;
            while (t) {
                if (t == (PogoBranch *)b) {
                    sum += count;
                    break;
                }
                unsigned char k = Read_kind(t);
                if (k == 0x1a) {
                    unsigned int flag = ((PogoLabel *)t->field_2c)->field_47;
                    flag >>= 2;
                    flag &= 1;
                    if (flag)
                        break;
                    sum += PogoIntrinBranchFromCount((Tuple *)t, b, count);
                } else {
                    unsigned int bits = 1u << k;
                    bits &= 0xa0000;
                    if (bits)
                        break;
                }
                t = t->field_18;
            }
            if (t && t != (PogoBranch *)b && Read_kind(t) != 0x1a) {
                unsigned char k = Read_kind(t);
                if (!IS_INTRIN(t))
                    sum += *t->field_20;
                else
                    sum += t->field_28->count;
            }
        }
        p = p->next;
    }
    return sum;
}
