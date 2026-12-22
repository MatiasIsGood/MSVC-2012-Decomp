// MdmRemoveOrModifyDef (mdmisc.obj): a store to a stack slot that is followed by a load from the same slot with the
// constant 0 (opcode 0x2b5 and a constant source) is taken out, and the instruction is returned as the next one to
// look at; a definition (opcode 3) of the symbol itself with the constant is turned into the move of 0 (0x13b). The
// symbol's definition is followed back to the constant it stands for.
struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 7 an integer constant
    unsigned char pad_d[3];
    unsigned char pad_10[0x18 - 0x10];
    Tuple *udLink;                  // 0x18: the use-def link of a leaf
    unsigned char pad_1c[0x28 - 0x1c];
    union {                         // 0x28: an integer constant's value, over what other kinds keep at +0x2c
        __int64 value;
        struct {
            tagSYM *reg;            // 0x28: the register's symbol
            int field_2c;
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagSYM {
    unsigned char pad_0[0xc];
    int field_c;                    // 0x0c: the register's number
    unsigned char pad_10[0x24 - 0x10];
    int field_24;                   // 0x24: where the slot begins
    int field_28;                   // 0x28: how long it is
    unsigned char pad_2c[0x3c - 0x2c];
    Tuple *field_3c;                // 0x3c: the symbol's definition
};

// The register operand of an instruction: its byte at +8 is 1 for a register.
struct RegOp {
    unsigned char pad_0[8];
    unsigned char opcode;           // 0x08
};

unsigned __fastcall MapOpcode(unsigned op);
int __fastcall MdmCCUsed(Tuple *t);
void __fastcall Remove(Tuple *t);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);

// @ 0x101414d0 open 81% layout: with the loop kept as written (`counts:entry=1000 bi@1.0=0:0:0 fill`, `speed:off`),
// `frame:align=pad`, `reg _t$1 ebx`, `reg _dst$1 edi` and `reg _s$1 esi` the walk to the constant is the
// original's; what differs is that the original keeps the symbol in its slot [ebp - 4], reading it from edx
// until it needs that register (`spill` does not give that), and that it tests the walk's result for null
// again after the test of the kind, a test c2 drops here in every shape of the walk (five tried) and under
// five profiles.
Tuple *__fastcall MdmRemoveOrModifyDef(Tuple *t, tagSYM *sym)
{
    Tuple *s = sym->field_3c;
    while (s && s->kind != 7)
        s = s->udLink;
    if (!s)
        return 0;
    Tuple *dst = t->dst;
    if (dst->kind != 1)
        return 0;
    if (t->opcode == 3) {
        if (dst->reg != sym)
            return 0;
        if (s->value != 0)
            return 0;
        if (MdmCCUsed(t))
            return 0;
        t->opcode = MapOpcode(0x13b);
        RemoveSrc(t, t->src);
        return 0;
    }
    if (t->opcode != 0x2b5)
        return 0;
    if (s->value != 0)
        return 0;
    Tuple *src = t->src;
    if (src->next->kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (reg != src->next->reg)
        return 0;
    if (sym->field_c != reg->field_c)
        return 0;
    int offset = sym->field_28;
    if (offset > reg->field_28)
        return 0;
    if (sym->field_24 + offset < reg->field_24 + reg->field_28)
        return 0;
    if (dst->next && dst->next->kind == 1 && ((RegOp *)dst->next->reg)->opcode != 1)
        return 0;
    Tuple *next = t->next;
    Remove(t);
    return next;
}
