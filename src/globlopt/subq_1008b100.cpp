// @ 0x1008b100 open 80% regalloc: retype loop and the 64-bit sub/dataaddr rewrite only approximate; code duplicated (577 vs 509 hot bytes)
// DisamCalcBinary: builds the temporary binary for a strength-reduced induction value and
// retypes the replicated tree.
#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *field_18;      // 0x18
    int field_20;         // 0x20
    tagSYM *field_24;     // 0x24 (base)
    tagSYM *equivNext;    // 0x28
    long offset;          // 0x2c
    long size;            // 0x30
};
struct tagLOOP {
    char field_0[4];
};

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
struct ThreadState {
    char field_0[0xdde4];
    Tuple *calcBufferHead;   // 0xdde4
    char field_dde8[4];
    Tuple *calcBufferTail;   // 0xdde8
};

void LoptCalcClear();
Tuple *Copy(Tuple *, int pool);
void LoptChangeLeafType(Tuple *, TupleType);
Tuple *MakeTmpBinary(unsigned, Tuple *, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
void SduReplicatePureTree(tagSYM *, Tuple **, Tuple **);
void InsertBefore(Tuple *, Tuple *);
int LurIsUnrenamableIV(Tuple *, tagLOOP *);
void DisamRemoveConvert(Tuple *);
void OptInstrExpr(Tuple *);
tagSYM *SymMakeEquiv(tagSYM *, unsigned, int, long);
void RemoveSrc(Tuple *, Tuple *);
void ChangeLeafType(Tuple *, TupleType);
unsigned MapOpcode(unsigned);

Tuple *__fastcall DisamCalcBinary(Tuple *a, Tuple *b, unsigned long op, tagLOOP *loop)
{
    LoptCalcClear();
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[_tls_index];
    Tuple *where = tls->calcBufferTail;
    TupleType ty = a->type;
    a = Copy(a, 0);
    b = Copy(b, 0);
    LoptChangeLeafType(b, ty);
    Tuple *t = MakeTmpBinary(op, a, ty, b, InsertBefore, where);
    Tuple *first, *last;
    SduReplicatePureTree((tagSYM *)t->dst->field_24, &first, &last);
    LoptCalcClear();
    Tuple *next;
    for (t = first; t; t = next) {
        next = t->next;
        InsertBefore(where, t);
    }
    for (t = first; t != last; t = t->next) {
        for (Tuple *s = t->src; s; s = s->next)
            if (((1 << s->kind) & 6) && !((tagSYM *)s->field_24)->field_18 && LurIsUnrenamableIV(s, loop))
                s->operandFlags |= 0x100;
        Tuple *s = t->src;
        int pass = 0;
        for (;;) {
            if (!s) {
                if (pass++)
                    break;
                s = t->dst;
                if (!s)
                    break;
            }
            if (s->kind == 7) {
                ChangeLeafType(s, ty);
            } else if ((s->type.bits & 0x1f000) != 0x5000) {
                s->type.bits ^= (s->type.bits ^ ty.bits) & 0x1ffff;
            }
            s = s->next;
        }
        if ((t->type.bits & 0xf000) != 0x5000)
            t->type = ty;
    }
    t = where->prev;
    tagSYM *sym = (tagSYM *)t->dst->field_24;
    for (tagSYM *e = sym->field_24; e; e = e->equivNext) {
        if (e == sym || (e->offset < sym->size + sym->offset && sym->offset < e->size + e->offset))
            e->field_18 = 0;
    }
    DisamRemoveConvert(tls->calcBufferHead);
    OptInstrExpr(t);
    t = where->prev;
    if (t->opcode == 0x52d) {
        Tuple *s = t->src;
        if (s->kind == 7 && s->next->kind == 5 && ((tagSYM *)s->next->field_24)->offset >= s->field_28) {
            tagSYM *eq = SymMakeEquiv(((tagSYM *)s->next->field_24)->field_24, 0x6000, 0,
                                      ((tagSYM *)s->next->field_24)->offset - s->field_28);
            RemoveSrc(t, s);
            t->opcode = MapOpcode(0x516);
            t->src->field_24 = (int)eq;
        }
    }
    for (first = tls->calcBufferHead; first; first = first->next)
        if (first->flags & 1)
            for (Tuple *s = first->src; s; s = s->next)
                if (s->kind == 2)
                    s->operandFlags &= ~0x100;
    return t;
}



