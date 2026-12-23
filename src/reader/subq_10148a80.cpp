// Popping the top value's destination as a memory reference of a type.
#include "tuple.h"

struct tagTUPSTACK {
    tagTUPSTACK *next;          // +0
    void *held;                // +4
    Tuple *top;                // +8
    int field_c;               // +0xc
    int field_10;
    tagTUPSTACK *prelist;       // +0x14
    tagTUPSTACK *postlist;      // +0x18
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    int field_34;
    void *field_38;
    int field_3c;
};
struct tagSYM {
    char field_0[0xa];
    unsigned char flags;    // +0xa
    char field_b;
    tagSYM *base;           // +0xc
    char field_10[8];
    Tuple *def;             // +0x18
    char field_1c[0xc];
    long offset;            // +0x28
};
extern __declspec(thread) int tls_123f4;
extern TupleType g_103ea4cc;
extern TupleType g_103ea4b0;

Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *__fastcall RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *__fastcall RdrBitExtract(tagTUPSTACK *, TupleType, unsigned short, unsigned char);
Tuple *__fastcall RdrBitAccess(tagTUPSTACK *, TupleType);
void __fastcall RdrAppendTuple(tagTUPSTACK *, Tuple *);
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
unsigned char __fastcall MscRestrictAlign(TupleType, unsigned char);
void __fastcall InsertListAfter(Tuple *, Tuple *);

// @ 0x10148a80 open 52% inline: the original inlines MakeIndir/MakeTmpUnary/MakeSym and the tuple makers, ours keeps calls; profile block order; frame align on forceable
Tuple *__fastcall RdrExtract(tagTUPSTACK *s, TupleType ty, unsigned long size, unsigned short flags,
                            unsigned char align)
{
    int vol = flags & 0x800;
    int fl1000 = (flags & 0x1000) == 0x1000;
    Tuple *v;

    if (s->field_c & 4) {
        s->field_c &= ~4;
        return RdrBitExtract(s, ty, flags, align);
    }
    v = RdrTopStackDst(s, 0, g_103ea4cc);
    RdrAddCvts(&v, g_103ea4b0, &s->top);
    if (v->operandFlags & 0x40)
        v = Tuple::Copy(v, 0);
    switch (v->kind) {
    case 1: {
        int doneSym = 0;
        if ((1 << v->kind) & 6) {
            Tuple *d = v->sym->def;
            Tuple *src;
            if (d != 0 && d->opcode == 0x52c && (src = d->src, src->kind == 3)
                && src->next->kind == 7 && src->next->field_28 >= 0
                && (src->sym->flags & 0x40) == 0) {
                tagSYM *eq;
                Tuple::Free(v);
                eq = SymMakeEquiv(src->sym, ty, size, src->next->field_28);
                v = Tuple::MakeSym(src->opcode, ty, eq);
                if (s->top == d)
                    s->top = d->prev;
                Tuple::Unlink(d);
                Tuple::Free(d);
                doneSym = 1;
            }
        }
        if (doneSym)
            break;
    }
        // fall through
    case 2:
        v = Tuple::MakeIndir(0x4fe, ty, 0, 0, v, 0, 0, align);
        break;
    case 3: {
        if (!tls_123f4 || ty.bits == v->type.bits || (v->sym->flags & 0x40) == 0) {
            Tuple::SetKind(v, (unsigned char)(v->kind != 3 ? 6 : 2));
            v->type = ty;
            if (v->kind == 2) {
                tagSYM *base = v->sym->base;
                v->sym = SymMakeEquiv(base, ty, size, v->sym->offset - base->offset);
            }
        } else {
            Tuple *t = Tuple::MakeTmpUnary(0x510, v->type, v, InsertListAfter, s->top);
            v = Tuple::MakeIndir(0x4fe, ty, 0, 0, t->dst, 0, 0, align);
            s->top = t;
        }
        break;
    }
    case 4: {
        Tuple *t = Tuple::MakeTmpUnary(0x510, v->type, v, InsertListAfter, s->top);
        v = Tuple::MakeIndir(0x4fe, ty, 0, 0, t->dst, 0, 0, align);
        s->top = t;
        break;
    }
    default: {
        Tuple *t = Tuple::MakeTmpUnary(0x510, v->type, v, InsertListAfter, s->top);
        if (align == 0xff) {
            unsigned n = (unsigned)v->field_24 | 8;
            unsigned b = (~(n - 1) >> 1) & (n >> 1);
            int k = 0;
            while (b != 0) {
                k++;
                b >>= 1;
            }
            align = (unsigned char)(k + 1);
        }
        v = Tuple::MakeIndir(0x4fe, ty, 0, 0, t->dst, 0, 0, align);
        s->top = t;
        break;
    }
    }
    RdrAppendTuple(s, v);
    if (vol)
        v->operandFlags |= 0x40;
    if (fl1000)
        v->flags |= 0x80;
    return v;
}
