// Lowering: making a call tuple and carrying over the register of its tail.
// This file declares its own Tuple to give the static callee its public name.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    unsigned char pad_0[0xc];
    unsigned char kind;
    unsigned char flags;
    unsigned char pad_e[0x1a];
    Tuple *reg;                                 // 0x28
    static Tuple *__fastcall MakeCall(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                      unsigned char cc, void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

struct ThreadState {
    char pad[0x10734];
    int probe;                                  // 0x10734
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x100e8c10 forced 0,4/1,2,3
Tuple *__fastcall LoMakeCall(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                             unsigned char cc, void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail)
{
    Tuple *call = Tuple::MakeCall(0x18, type, a, b, 0, Tuple::InsertBefore, tail);
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->probe != 0 && (tail->flags & 1) && tail->reg) {
        call->reg = tail->reg;
        tail->reg = 0;
    }
    return call;
}
