// OptCleanupHelper: phase 3 of the pure-expression optimizer - lengthen/shorten fixups, peepholes,
// constant folding (optimize.obj).
#include "tuple.h"

// @ 0x10170ba0 open 80% regalloc: OptFixup is inlined here (FactUnary / OptDistrib / OptFoldConvert / OptPopShortenConvert) and the WVM checks are split cold in the original; ours keeps parent in a third slot ([ebp-0xc]) where the original spills it to [ebp-4] (push ecx, push ecx) and keeps t in esi

// The compiler's thread state; only the WVM flag is read here.
struct OptimizeTls {
    char pad_0[0x123f4];
    int wvmFlag;            // 0x123f4
};
extern __declspec(thread) OptimizeTls tls_0;

Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int flag);
Tuple *__fastcall OptPeeps(Tuple *t, Tuple *parent);
Tuple *__fastcall OptConstFold(Tuple *t, Tuple *parent);
Tuple *__fastcall FactUnary(Tuple *t, Tuple *parent, unsigned long);
Tuple *__fastcall OptLengthenShorten(Tuple *t, Tuple *c);
Tuple *__fastcall OptFoldConvert(Tuple *t, Tuple *parent);
int __fastcall OptDistrib(Tuple **pt, unsigned long op, Tuple *parent);
Tuple *__fastcall OptPopShortenConvert(Tuple *t, Tuple *parent);
void __fastcall OptRemoveLengthenShorten(Tuple *instr, Tuple *src);

// Whether the tuple is a leaf: a kind the leaf mask holds.
static __forceinline int IsLeaf(Tuple *t)
{
    return ((1 << t->kind) & 0xffe) != 0;
}

Tuple *__fastcall OptCleanupHelper(Tuple *t, Tuple *parent, int flag)
{
    Tuple *c;
    Tuple *nx;
    Tuple *r;

    t = OptPushLengthConvert(t, parent, flag);
    int sub = 0;
    if (!IsLeaf(t) && flag != 0) {
        switch (t->opcode) {
        case 0x514:                     // convert
        case 0x52c:                     // add
        case 0x537:                     // shift right
            sub = 1;
        }
    }
    for (c = t->src; c != 0; c = nx) {
        nx = c->next;
        if (!IsLeaf(c))
            OptCleanupHelper(c, t, sub);
        else if (tls_0.wvmFlag != 0)
            OptLengthenShorten(t, c);
    }
    // OptFixup, inlined:
    if (tls_0.wvmFlag != 0)
        t = OptPopShortenConvert(t, parent);
    switch (t->opcode) {
    case 0x52c:                         // add: factor a unary operand
        t = FactUnary(t, parent, 0);
        break;
    case 0x537:                         // shift right by an and: distribute it
        if (t->src->opcode == 0x531)
            OptDistrib(&t, 0x531, parent);
        break;
    case 0x514:                         // convert: fold convert(convert)
        if (tls_0.wvmFlag != 0)
            t = OptFoldConvert(t, parent);
        break;
    case 0x53d:                         // compare: nothing to fix up
        break;
    }
    if (tls_0.wvmFlag == 0 || t->opcode != 0x514)
        t = OptPeeps(t, parent);
    r = OptConstFold(t, parent);
    if (tls_0.wvmFlag != 0 && !IsLeaf(r)) {
        for (c = r->src; c != 0; c = nx) {
            nx = c->next;
            for (Tuple *s = c->src; s != 0; s = s->next)
                OptRemoveLengthenShorten(s, c);
        }
    }
    return r;
}

