// Return-instruction lowering in lowerw.obj.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
};
struct LowerTls {
    char field_8[0x12430];
    Tuple *tail;                // the instruction new ones are inserted before
};
extern __declspec(thread) LowerTls tls_8;

// @ 0x10181960 forced conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2
void __fastcall WvmMakeReturn(unsigned long opcode, TupleType type)
{
    LowerTls *state = &tls_8;
    __assume(state != 0); // Materialize the state pointer at TLS offset 8.
    Tuple::MakeReturn(opcode, type, 0, 0, Tuple::InsertBefore, state->tail);
}
