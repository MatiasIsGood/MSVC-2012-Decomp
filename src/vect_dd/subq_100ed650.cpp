// @ 0x100ed650 open 68% other: term/ival logic only partly recovered from the listing; the FixIval/DeriveStride calls match but the block flow, argument reuse and registers differ
// Separable (SIV) dependence test for two subscripts: compares their term chains and derives the
// loop-invariant values and strides. vect_dd.obj.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;                 // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    char field_d[3];
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    int field_1c;                  // 0x1c
    char field_20[8];
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
};
struct Term {
    int field_0;                   // 0x00
    Tuple *tuple;                  // 0x04
    Tuple *constant;               // 0x08
    int field_c;                   // 0x0c
    int field_10;                  // 0x10
    int field_14;                  // 0x14
    short field_18;                // 0x18
    unsigned char field_1a;        // 0x1a
};
struct Subscript {
    Subscript *next;               // 0x00
    Term *terms;                   // 0x04
};
class DataDependence {
    static bool DD_IsSIV(Subscript *, Subscript *, int *, Tuple **, int *, Tuple **, int *,
                         Tuple **, int *, Tuple **, int *, bool *);
};
Tuple *__fastcall DD_DeriveDoLoopStrideFromIv(Tuple *);
__int64 __fastcall FixIval(TupleType, int, int);

// The loop-invariant value of one term: its tuple's value (0x28/0x2c) fixed to the tuple's type.
static __forceinline int TermIval(Term *term, Tuple **out, int *high)
{
    Tuple *x;
    if (term->field_10 != 0) {
        x = (Tuple *)term->field_10;
        *out = (Tuple *)&x->field_28;
    } else if (term->field_1a == 0xff) {
        x = term->constant;
        *out = x;
    } else if (term->constant != 0) {
        x = term->constant;
        *out = x;
    } else if (term->field_c != 0) {
        x = (Tuple *)term->field_c;
        *out = x;
    } else if (term->field_14 != 0) {
        x = (Tuple *)term->field_14;
        *out = x;
    } else {
        *out = 0;
        return 0;
    }
    __int64 iv = FixIval(x->type, x->field_28, x->field_2c);
    *out = (Tuple *)(int)iv;
    *high = (int)(iv >> 32);
    return 1;
}

bool __fastcall DataDependence::DD_IsSIV(Subscript *s1, Subscript *s2,
    int *a, Tuple **b, int *c, Tuple **d, int *e, Tuple **f, int *g, Tuple **h, int *i,
    bool *noWrap)
{
    Term *t1 = s1->terms;
    Term *t2 = s2->terms;
    int high = 0;
    bool same;

    *noWrap = false;
    if (t1->field_0 != 0 || t2->field_0 != 0)
        return false;
    if (t1->tuple != 0 && t2->tuple != 0 && t1->tuple->prev != t2->tuple->prev)
        return false;

    *c = 0;
    *a = 0;
    *b = 0;
    *d = 0;
    if (t1->tuple != 0) {
        *a = 1;
        TermIval(t1, b, &high);
    }
    *g = 0;
    *e = 0;
    *f = 0;
    *h = 0;
    if (t2->tuple != 0) {
        *e = 1;
        TermIval(t2, f, &high);
    }
    if (t1->tuple != 0) {
        Tuple *x = DD_DeriveDoLoopStrideFromIv(t1->tuple);
        if (x != 0) {
            __int64 iv = FixIval(x->type, x->field_28, x->field_2c);
            *i = (int)iv;
            high = (int)(iv >> 32);
        }
    }
    int v1 = *a;
    int v2 = *e;
    if (v1 == 0 || v2 == 0)
        return false;
    same = v1 == v2 || v1 == -v2;
    if (!same) {
        *noWrap = true;
        return false;
    }
    return true;
}

