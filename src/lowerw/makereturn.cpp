// Return-instruction lowering in lowerw.obj.
// build: ltcg
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
};

extern volatile int g_ret_sink;
__declspec(noinline) Tuple *Tuple::MakeReturn(unsigned long op, TupleType type, Tuple *, Tuple *src,
                                              InsertFn insert, Tuple *where)
{
    g_ret_sink = (int)(op + type.bits + (unsigned)src + (unsigned)where);
    if (insert)
        insert(where, src);
    return src;
}

// Keep src and insert non-constant across callers in the linked unit.
Tuple *WvmMakeReturnOtherCaller(unsigned long op, TupleType type, Tuple *src, Tuple *where)
{
    return Tuple::MakeReturn(op, type, 0, src, Tuple::InsertAfter, where);
}

struct LowerTlsBlock {
    char pad[8];
    char body[0x12430];
    Tuple *tail;
};
__declspec(thread) LowerTlsBlock lower_tls;

// @ 0x10181960 exact
void __fastcall WvmMakeReturn(unsigned long opcode, TupleType type)
{
    char *state = lower_tls.body;
    __assume(state != 0);
    Tuple::MakeReturn(opcode, type, 0, 0, Tuple::InsertBefore, *(Tuple **)(state + 0x12430));
}
