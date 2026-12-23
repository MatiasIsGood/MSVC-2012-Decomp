// build: ltcg
// Turns a multiply by a constant into a cheaper shift/lea/add sequence.
#include "tuple.h"

struct msnode {
    msnode *from;        // 0x00
    int field_4;         // 0x04
    __int64 value;       // 0x08
    int cost;            // 0x10
    int operation;       // 0x14
    msnode *next;        // 0x18
    int field_1c;        // 0x1c
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;      // 0x08
    char field_9[0x0f];
    Tuple *def;              // 0x18
};

struct IconLeaf {
    char pad_0[0x28];
    __int64 value;           // 0x28
};

extern __declspec(thread) msnode **tls_f600;
msnode *MsLookup(msnode **table, __int64 value);
msnode *MsFindSequence(unsigned budget, __int64 n);
__int64 MsMakeOdd(__int64 n, __int64 *shift);
unsigned MsEstimateCost(Tuple *t, __int64 unused);
int MsEmitCode(msnode *seq, Tuple **local, Tuple *t);
__int64 MsEmitShift(__int64 target, __int64 value, Tuple **result, Tuple *where);
Tuple *MakeTmpUnary(unsigned opcode, TupleType type, Tuple *src,
                    void (*insert)(Tuple *, Tuple *), Tuple *where);
void Volatilize(Tuple *t, int on);
Tuple *RemoveSrc(Tuple *t, Tuple *src);
void CopyDebugTags(Tuple *a, Tuple *b);
unsigned long MapOpcode(unsigned long opcode);

#define MS_BIG 0x7fffffff

// @ 0x10195730 open 86% layout: 64-bit multiplier path hoisted inline instead of the original's out-of-line power-of-two block; register assignment and profiled block order differ
int __fastcall MsGenMulShift(Tuple *t)
{
    __int64 m = ((IconLeaf *)t->src->next)->value;
    if ((m >> 32) != 0) {
        if ((m & (m - 1)) != 0)
            m = (long)(int)m;
    }
    if (m == 0)
        return MS_BIG;
    unsigned budget = MsEstimateCost(t, 0);
    msnode *seq;
    Tuple *local, *s, *tmp;
    int cost;
    if (m & 1) {
        seq = MsFindSequence(budget, m);
        if (!seq->from || seq->cost >= budget)
            return MS_BIG;
        s = t->src;
        if (s->kind != 1 || s->sym->kind != 3 || !s->sym->def) {
            tmp = MakeTmpUnary(0x510, s->type, s, Tuple::InsertBefore, t);
            if (*(int *)&t->src->block & 0x100)
                Volatilize(tmp, 0);
            Tuple::ReplaceSrc(t, t->src, tmp->dst);
        }
        local = t->src;
        MsEmitCode(seq, &local, t);
        RemoveSrc(t, t->src->next);
        if (t->src != local)
            Tuple::ReplaceSrc(t, t->src, local);
        cost = seq->cost;
    } else {
        __int64 shift;
        __int64 odd = MsMakeOdd(m, &shift);
        int c = (int)shift;
        if ((int)(budget - c) <= 0)
            return MS_BIG;
        seq = MsFindSequence(budget - c, odd);
        if (seq == 0 || !seq->from || seq->cost >= budget)
            return MS_BIG;
        s = t->src;
        if (s->kind != 1 || s->sym->kind != 3 || !s->sym->def) {
            tmp = MakeTmpUnary(0x510, s->type, s, Tuple::InsertBefore, t);
            if (*(int *)&t->src->block & 0x100)
                Volatilize(tmp, 0);
            Tuple::ReplaceSrc(t, t->src, tmp->dst);
        }
        local = t->src;
        {
            int r = MsEmitCode(seq, &local, t);
            MsEmitShift(m, r, &local, t);
        }
        RemoveSrc(t, t->src->next);
        Tuple::ReplaceSrc(t, t->src, local);
        cost = seq->cost;
    }
    t->opcode = MapOpcode(0x510);
    return cost;
}
