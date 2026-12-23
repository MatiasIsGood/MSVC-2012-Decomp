// build: ltcg
// A loop-invariant difference as a region constant (globlopt.obj).
#include "tuple.h"

class tagBV;
struct tagSYM {
    char field_0[0x1c];
    int field_1c;           // 0x1c
    int field_20;          // 0x20
    char field_24[0x16];
    unsigned short field_3a; // 0x3a
};
Tuple *__fastcall MakeHshSym(unsigned long, TupleType, Tuple *, Tuple *);
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct ThreadState {
    char field_0[0xdd94];
    tagBV *field_dd94;          // 0xdd94
    char field_dd98[0xde28 - 0xdd98];
    tagBV *field_de28;          // 0xde28
    char field_de2c[0xde54 - 0xde2c];
    Tuple *field_de54;          // 0xde54
};

char *getmem(unsigned, unsigned);
Tuple *__fastcall LoptCalcBinary(Tuple *, Tuple *, unsigned long);
unsigned char __fastcall LoptIsRegionConstant(Tuple *);
unsigned char __fastcall LoptIsTreeRegionConstant(Tuple *);
void __fastcall SymFree(tagSYM *);
void __fastcall SduMoveTreeBefore(Tuple *, Tuple *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
Tuple *__fastcall HshLookUp(Tuple *, TupleType, Tuple *, Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);
__int64 __fastcall FixIval(__int64, TupleType);
void __fastcall GoptRehashLexicalRange(Tuple *, Tuple *);

// @ 0x10159e10 open 83% other: function grew two flag parameters since 2005; flag-dependent branches and the rehash loop approximated, MakeHshSym declared as a free function
Tuple *__fastcall LoptDiffToConst(Tuple *a, Tuple *b, unsigned char f1, unsigned char f2)
{
    Tuple *t = LoptCalcBinary(a, b, 0x52d);
    Tuple *s = t->src;
    unsigned long op = 0x52c;
    Tuple *d;

    if (t->opcode == 0x510) {
        if (LoptIsRegionConstant(s))
            return s;
    }
    if (t->opcode == 0x52d) {
        if (!f1 && !LoptIsRegionConstant(s))
            return 0;
        if (!f2 && !LoptIsRegionConstant(s->next))
            return 0;
    }
    if (t->opcode == 0x52d) {
        if (s->next->kind == 7) {
            // constant second operand: make it a hashed add of the negated constant
            Tuple *c = Tuple::Copy(t, 0);
            __int64 neg = -*(__int64 *)&s->next->field_28;
            s->next->field_28 = (int)FixIval(neg, t->type);
            s->next->field_2c = (int)(FixIval(neg, t->type) >> 32);
            Tuple *nd = MakeHshSym(0x52c, c->type, c->dst, c->src->next);
            SymFree((tagSYM *)c->dst->sym);
            Tuple *r = Tuple::ReplaceDst(c, c->dst, nd);
            SduMoveTreeBefore(((ThreadState *)((void **)__readfsdword(0x2c))[tls_index])->field_de54, c);
            ((tagSYM *)r->sym)->field_3a |= 6;
            SbvSetBit(((ThreadState *)((void **)__readfsdword(0x2c))[tls_index])->field_dd94, ((tagSYM *)r->sym)->field_20);
            SbvSetBit(((ThreadState *)((void **)__readfsdword(0x2c))[tls_index])->field_de28, ((tagSYM *)r->sym)->field_20);
            return r;
        }
        if (!f1 && !f2) {
            Tuple *c = Tuple::Copy(t, 0);
            Tuple *nd = MakeHshSym(0x52d, c->type, c->dst, c->src->next);
            SymFree((tagSYM *)c->dst->sym);
            Tuple *r = Tuple::ReplaceDst(c, c->dst, nd);
            ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
            SduMoveTreeBefore(tls->field_de54, c);
            ((tagSYM *)r->sym)->field_3a |= 6;
            SbvSetBit(tls->field_dd94, ((tagSYM *)r->sym)->field_20);
            SbvSetBit(tls->field_de28, ((tagSYM *)r->sym)->field_20);
            return r;
        }
    }
    if (t->opcode == 0x52c || t->opcode == 0x52d) {
        d = Tuple::Copy(t, 0);
        ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
        Tuple *before = tls->field_de54->prev;
        SduMoveTreeBefore(tls->field_de54, d);
        Tuple *p = before->next;
        GoptRehashLexicalRange(p, d);
        for (Tuple *q = p; q != d->next; q = q->next) {
            Tuple *x = q->dst;
            if (x == 0 || (((1 << x->kind) & 6) == 0 || ((tagSYM *)x->sym)->field_1c == 0))
                continue;
            ((tagSYM *)x->sym)->field_3a |= 6;
            SbvSetBit(tls->field_dd94, ((tagSYM *)x->sym)->field_20);
            SbvSetBit(tls->field_de28, ((tagSYM *)x->sym)->field_20);
        }
        return d;
    }
    return 0;
}
