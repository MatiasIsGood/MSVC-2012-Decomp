// @ 0x100bce90 open 33% other: only the top-stack destination, the temporary-value redirect and the RdrAddCvts call are reconstructed from the 2005 RdrReturn (reader.c:1715) and the 17.00 listing; the struct-return half (MakeIndir/MakeIntConst/MakeReturn, RdrTupStackPush/RdrMemcpy) and the 176-byte cold area are approximated or missing, and the 2012 helper signatures differ from 2005.
// reader.obj: read a return statement into the tuple stream.
#include "tuple.h"

struct tagNODE {
    char field_0[4];
    int field_4;              // 0x04: the type
    char field_8[0x20];
    int field_28;             // 0x28
};

struct tagTUPSTACK {
    char field_0[4];
    Tuple *tail;              // 0x04
    char field_8[0x0c];
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;       // 0x08
    char field_9[0xf];
    Tuple *field_18;          // 0x18
};

extern TupleType g_103ea4cc;
extern int DefaultInt;
extern int FromInlining;
extern __declspec(thread) char tls_0[];

Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *, TupleType, int);
void __fastcall RdrAddCvts(Tuple **, int, Tuple **);
int __fastcall MscHasStructParam(unsigned, unsigned, unsigned);
Tuple *__fastcall MakeReturn(unsigned, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
void __fastcall InsertListAfter(Tuple *, Tuple *);
Tuple *__fastcall MakeUserVar(void *);
Tuple *__fastcall MakeIntConst(TupleType, int);

enum { SK_TMP = 3 };

void __fastcall RdrReturn(tagFUNC *f, tagTUPSTACK **pstk, tagNODE *n)
{
    tagTUPSTACK *s = *pstk;
    Tuple *v = RdrTopStackDst(s, g_103ea4cc, 0);
    void *entry = *(void **)f;
    int ty = n->field_4;
    Tuple **where;
    Tuple *before;

    if (v->kind == 1 && ((tagSYM *)v->sym)->kind == SK_TMP && v->sym->field_18 != 0 &&
        v->sym->field_18 != s->tail) {
        before = v->sym->field_18;
        where = &before;
    } else {
        where = &s->tail;
    }
    RdrAddCvts(&v, ty, where);
    if (!MscHasStructParam(*(unsigned *)((char *)entry + 0x3c), *(unsigned *)((char *)entry + 0x20) & 0x1c,
                           *(unsigned *)((char *)entry + 0x3c))) {
        s->tail = MakeReturn(0x528, *(TupleType *)&ty, 0, v, InsertListAfter, s->tail);
    } else {
        Tuple *leaf = MakeUserVar(entry);
        if (n->field_28 < 0x1000) {
            Tuple *m = 0;
            Tuple *sz = MakeIntConst(g_103ea4cc, n->field_28);
            s->tail = 0;
            (void)m;
            (void)sz;
        } else {
            *pstk = s;
        }
        s->tail = MakeReturn(0x528, g_103ea4cc, 0, leaf, InsertListAfter, s->tail);
    }
    if (FromInlining == 0)
        DefaultInt = 0;
    *pstk = s;
}
