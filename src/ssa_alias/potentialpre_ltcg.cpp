// build: ltcg
// SsaPotentialPRE (ssa_alias). The whole-program link knows that Tuple::set_ssa_DefNo leaves ecx (the tuple) alone,
// so t1 stays in ecx over the call; the body below is the real set_ssa_DefNo (tupleGetSet/operands.cpp,
// 0x1008f5b0), which does the same.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; unsigned char field_24_byte; }; // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30

    void set_ssa_DefNo(unsigned value);
};

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// Keep the link from folding value == 0 into set_ssa_DefNo.
void set_ssa_DefNo_elsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// @ 0x1008ee20 open 89% other: registers right (t1 stays in ecx); left: this file's only calls of set_ssa_DefNo pass 0, so the link drops the constant argument (push ecx, the original push 0), and the loop test sits at the bottom (block order)
void __fastcall SsaPotentialPRE(Tuple *t1, Tuple *t2)
{
    if (t2->field_24_byte) {
        t1->prev = 0;
        return;
    }
    for (Tuple *p = t2->src; p; p = p->next) {
        if (p->prev == t1) {
            t1->set_ssa_DefNo(0);
            t1->field_14 &= ~3;
            return;
        }
    }
    t1->field_14 &= ~3;
    t1->set_ssa_DefNo(0);
}
