// build: ltcg
// Strength reduction: append the sources of one tuple to the new instruction (lur.obj).
#include "impl.h"

enum SR_Action { SR_None = 0, SR_Add = 1, SR_Rotate = 2 };

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
struct RedTls {
    char pad[0x114d4];
    int lastDefNo;
};
#define TLS_STATE ((RedTls *)((char *)((void **)__readfsdword(0x2c))[tls_index] + 8))

int __fastcall LurFindVar(Tuple *t, Tuple **arr, int n);
Tuple *__fastcall LurFindInIvHash(Tuple *, tagBLOCK *, int, SR_Action);
Tuple *__fastcall LurAddToIvHash(Tuple *, Tuple *, TupleType, int, SR_Action);

// @ 0x1004ae50 open 63% other: 2008-only function reconstructed from the listing; missing paths (hash tuple match, SSA temp chain) and register allocation differ
void __fastcall LurStrengthReduceAppendSrc(Tuple *t, Tuple *s, TupleType type, Tuple **arr, int *n,
                                           tagBLOCK *block, SR_Action action)
{
    Tuple *iv = 0;
    Tuple *found = 0;
    int value = 0;
    int valueHigh = 0;
    RedTls *st = TLS_STATE;

    if ((1u << s->kind) & 0x180) {
        value = s->field_28;
        valueHigh = s->field_2c;
    } else {
        iv = LurFindInIvHash((Tuple *)s->prev, block, 1, action);
        if (iv == 0) {
            iv = LurAddToIvHash((Tuple *)s->prev, (Tuple *)1, type, 1, action);
            if (iv->prev != 0)
                return;
        }
        if (!LurFindVar(s, arr, *n)) {
            arr[*n] = (Tuple *)s->prev;
            ++*n;
        }
        if ((type.bits & 0x1f000) == 0x1000) {
            Tuple *konst = Tuple::MakeIntConst(type, (__int64)valueHigh << 32 | (unsigned)value);
            Tuple::AppendSrc(t, konst);
            return;
        }
        if ((1u << s->kind) & 0x180) {
            if ((valueHigh > 0) || (valueHigh == 0 && (unsigned)value < 0)) {
                // cold: negate the 64-bit value
                value = -(int)value;
                valueHigh = ~valueHigh + (value == 0);
            }
            Tuple *konst = Tuple::MakeIntConst(g_103e7fc0, (__int64)1 << s->kind);
            Tuple *tmp = Tuple::MakeTmpUnary(0x50d, g_103e7fc0, konst, Tuple::InsertBefore, 0);
            tmp->field_2c = t->field_2c;
            tmp->set_ssa_DefNo(++st->lastDefNo);
            Tuple *dst = tmp->dst;
            dst->field_14 = (dst->field_14 & ~1) | 2;
            dst->prev = tmp;
            Tuple::AppendSrc(t, tmp->dst);
            found = tmp;
        } else {
            if (iv->opcode != 0x529 && iv->opcode != 0x510) {
                Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, iv, Tuple::InsertBefore, 0);
                tmp->src->prev = iv;
                tmp->src->field_14 &= ~3;
                found = tmp;
            }
        }
    }
    (void)found;
}
