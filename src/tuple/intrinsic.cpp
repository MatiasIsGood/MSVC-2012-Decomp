// Three-source temporary intrinsic helper in tuple.obj.
// build: ltcg /Ob1 /EHs-c-
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *,
                                   unsigned short, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};

extern volatile int g_intrin_sink;
__declspec(noinline) Tuple *Tuple::MakeTmpIntrinsic(unsigned long, TupleType type, Tuple *a, Tuple *b,
                                                    Tuple *c, Tuple *, unsigned short number,
                                                    Insert insert, Tuple *where)
{
    g_intrin_sink = (int)(type.bits + (unsigned)a + (unsigned)b + (unsigned)c + number + (unsigned)where);
    if (insert)
        insert(where, a);
    return a;
}

// Keep the callback and first three sources non-constant across callers in the linked unit.
Tuple *MakeTmpIntrinsicOtherCaller(TupleType type, Tuple *a, Tuple *b, Tuple *c, unsigned short n, Tuple *where)
{
    return Tuple::MakeTmpIntrinsic(0x553, type, a, b, c, 0, n, Tuple::InsertListAfter, where);
}

// @ 0x101e7800 forced frame align pad
Tuple *Tuple::MakeTmpIntrinsic(unsigned short n, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                               Insert, Tuple *where)
{
    return MakeTmpIntrinsic(0x553, type, a, b, c, 0, n, InsertBefore, where);
}
