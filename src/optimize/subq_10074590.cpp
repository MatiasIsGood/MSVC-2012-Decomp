// @ 0x10074590 open 78% regalloc: OPASSIGN case follows the 2005 reference; the OPADD case is a simplified 2005/2012 hybrid (optryneg/neg-first/sub+add split approximate) and the build duplicates code (668 vs 551 hot bytes)
// OptFinalPeeps: last peepholes on a lowered tuple tree, recursively on its sources:
// shortens converts on assignments and folds negations into add/sub pairs.
#include "tuple.h"

struct tagSYM {
    char field_0[0x10];
    Tuple *field_10;   // 0x10
};
struct ThreadState {
    char field_0[0x123f4];
    int field_123f4;   // 0x123f4 (managed / Wvm flag)
};

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

Tuple *OptPushShortConvert(Tuple *, Tuple *);
int OptTryNeg(Tuple *, Tuple *, int);
void UnlinkSrc(Tuple *, Tuple *);
Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
void DetachInstrMemRefRegs(Tuple *);
unsigned MapOpcode(unsigned);

static __forceinline int isLeaf(Tuple *t)
{
    return ((1u << t->kind) & 0xffe) != 0;
}

Tuple *__fastcall OptFinalPeeps(Tuple *t, Tuple *parent)
{
    Tuple *nx;
    for (Tuple *l = t->src; l; l = nx) {
        nx = l->next;
        if (l->flags & TUPLE_IS_INSTR)
            OptFinalPeeps(l, t);
    }
    switch (t->opcode) {
    case 0x510: {
        ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[_tls_index];
        if (tls->field_123f4 != 0 && t->src->opcode == 0x514 &&
            ((1u << t->dst->kind) & 0x7e) != 0 && ((1u << (t->type.bits >> 12)) & 0x1e) != 0 &&
            (t->type.bits & 0xfff) < 4) {
            Tuple *x = t->src->src;
            if (((1u << (x->type.bits >> 12)) & 0x1e) != 0 && (x->type.bits & 0xfff) == 4) {
                if (!isLeaf(x)) {
                    for (Tuple *l = x->src; l; l = l->next) {
                        if (!isLeaf(l)) {
                            if (l->opcode != 0x514)
                                return t;
                            x = l->src;
                            if (x->type.bits != t->dst->type.bits)
                                return t;
                            if (!isLeaf(x))
                                return t;
                        }
                    }
                }
                t->src = OptPushShortConvert(t->src, t);
            }
        }
        break;
    }
    case 0x52c: {
        int intmode = (t->type.bits & 0xf000) != 0x5000;
        Tuple *acc = 0;
        Tuple *pend = 0;
        for (Tuple *l = t->src; l; l = nx) {
            nx = l->next;
            Tuple *keep = acc;
            if (OptTryNeg(l, t, intmode) == 0)
                continue;
            if (acc == 0) {
                while (l->opcode == 0x13b) {
                    if (l == 0) {
                        l = t->src->next;
                        break;
                    }
                    l = l->next;
                }
                UnlinkSrc(t, l);
                l->next = t->src;
                t->src = l;
                if (isLeaf(l))
                    l->operandFlags |= 0x10;
                nx = t->src->next->next;
            }
            if (intmode == 0 && nx == 0) {
                t->opcode = 0x52d;
                keep = 0;
                continue;
            }
            Tuple *after = l->next;
            UnlinkSrc(t, after);
            TupleType ty = t->type;
            Tuple *sub = MakeTmpUnary(0x52d, ty, after, 0, 0);
            if (!isLeaf(sub)) {
                DetachInstrMemRefRegs(sub);
                *((unsigned char *)sub + 0x24) = 2;
            }
            if (keep != 0) {
                UnlinkSrc(t, l);
                Tuple *add = MakeTmpUnary(0x52c, ty, l, 0, 0);
                if (!isLeaf(add)) {
                    DetachInstrMemRefRegs(add);
                    *((unsigned char *)add + 0x24) = 2;
                }
                keep->next = l;
                l->next = 0;
                add->src = t->src;
                l = add;
            }
            acc = sub;
            pend = l;
        }
        if (t->src->next == 0) {
            UnlinkSrc(t, t->src);
            t->opcode = MapOpcode(0x52d);
        }
        break;
    }
    }
    return t;
}

