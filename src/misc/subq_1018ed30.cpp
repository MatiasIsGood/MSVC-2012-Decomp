// @ 0x1018ed30 open 72% regalloc: profile-moved cold blocks and register/spill assignment; the question/negation pattern, CmpLeafs/CmpInstrs checks and intrinsic paths are in place
// MscQuestionToAbs: rewrites a question tuple whose arms differ by a negation
// into an abs-like intrinsic call.
#include "tuple.h"

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned flags;                 // 0x08
    tagSYM *base;                   // 0x0c
    int field_10;                   // 0x10
    int field_14;
    Tuple *definition;              // 0x18
};

struct FloatZero {
    int field_0;
};
extern FloatZero Flzero;

int __fastcall CmpLeafs(Tuple *, Tuple *);
int __fastcall CmpInstrs(Tuple *, Tuple *);
int __fastcall FMexact_match(void *, FloatZero *);
int __fastcall MdmHoistIntrinsicCalls(int);
Tuple *__fastcall MakeIntrinsic(TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
Tuple *__fastcall MakeTmpReg(TupleType);
void __fastcall AppendDst(Tuple *, Tuple *);
Tuple *__fastcall UnlinkDst(Tuple *, Tuple *);
Tuple *__fastcall UnlinkSrc(Tuple *, Tuple *);
void __fastcall SduRemoveTree(Tuple *);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);

int __fastcall MscQuestionToAbs(Tuple *t, int flag, Tuple **out)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    Tuple *a = src->next;
    Tuple *b = a->next;
    unsigned char mode = (unsigned char)t->field_3c;
    if (mode == 1)
        return 0;
    if (mode == 2)
        return 0;

    Tuple *neg = 0;
    Tuple *leaf = 0;
    if ((((1u << a->kind) & 6) != 0) && (neg = a->sym->definition) != 0 && neg->opcode == 0x516) {
        leaf = b;
    } else if ((((1u << b->kind) & 6) != 0) && (neg = b->sym->definition) != 0 && neg->opcode == 0x516) {
        leaf = a;
    } else {
        return 0;
    }

    Tuple *c = src->sym->definition->src;
    Tuple *k = c->next;
    if (c->kind == 7) {
        if (k->kind != 7)
            return 0;
    } else if (k->kind != 7)
        return 0;
    if (k->field_28 || k->field_2c)
        return 0;
    if (!c)
        return 0;
    if (CmpLeafs(neg->src, leaf) != 0)
        return 0;
    if (CmpLeafs(c, leaf) != 0)
        return 0;

    int same = 0;
    Tuple *negSrc = neg->src;
    if (((1u << leaf->kind) & 6) != 0 && leaf->sym->definition
        && ((1u << negSrc->kind) & 6) != 0 && negSrc->sym->definition
        && ((1u << c->kind) & 6) != 0 && c->sym->definition) {
        if (CmpInstrs(negSrc->sym->definition, leaf->sym->definition) != 0)
            return 0;
        if (CmpInstrs(c->sym->definition, neg->sym->definition) == 0)
            same = 1;
    }

    int intrinsic;
    switch (t->type.bits) {
    case 0x1001: intrinsic = 0x10; break;
    case 0x1002: intrinsic = 0x11; break;
    case 0x1004: intrinsic = 0xf; break;
    case 0x2002: intrinsic = 0x11; break;
    case 0x2004: intrinsic = 0xe; break;
    case 0x2008: intrinsic = 0xd; break;
    default: return 0;
    }
    if (MdmHoistIntrinsicCalls(intrinsic) != 0)
        return 0;
    if (flag != 0) {
        if (mode == 6 || mode == 4)
            return 0;
        if (k != c)
            return 0;
        if (leaf != src)
            return 0;
    }
    UnlinkDst(t, dst);
    UnlinkSrc(t, leaf);
    Tuple *n;
    if (same) {
        n = MakeTmpUnary(0x50d, leaf->type, leaf, InsertBefore, t);
        n = MakeIntrinsic(leaf->type, n->dst, 0, 0, 0, neg, InsertBefore, t);
    } else {
        UnlinkDst(n, dst);
        AppendDst(n, MakeTmpReg(leaf->type));
        Tuple *d2 = n->dst;
        if (d2->sym->base->field_10 != 0)
            return 0;
        d2->sym->definition = n;
        n = MakeUnary(0x516, leaf->type, n->dst, neg, InsertBefore, t);
    }
    Tuple *d = n->dst;
    tagSYM *sy = d->sym;
    if (sy->base->field_10 != 0)
        return 0;
    sy->definition = n;
    *out = n;
    SduRemoveTree(t);
    return 1;
}
