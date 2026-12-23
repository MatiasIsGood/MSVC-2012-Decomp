// LurStrengthReductionNewInstr (lur.obj): the instruction that replaces one the strength reduction rewrites.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
enum SR_Action { SR_NONE };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                // 0x08
    char field_c[0x1c];
    __int64 value;                  // 0x28: of an integer constant
    Tuple *src;                     // 0x30
    static Tuple *MakeInstr(unsigned long opcode, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                unsigned short number, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

unsigned short __fastcall LurGetRotateOpcode(int size, int left);

// @ 0x1004b920 open
Tuple *__fastcall LurStrengthReductionNewInstr(Tuple *base, TupleType type, SR_Action action)
{
    unsigned opcode = base->opcode;
    if (!action || opcode == 0x529 || opcode == 0x510)
        return Tuple::MakeInstr(opcode, type, 0, 0);
    Tuple *count = base->src->next;
    int left = opcode == 0x52c;
    if (count->value < 0)
        left = !left;
    return Tuple::MakeIntrinsic(0x553, type, 0, 0, 0, 0, 0, LurGetRotateOpcode(type.bits & 0xfff, left), 0, 0);
}
