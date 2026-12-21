// build: ltcg /Ob1
class TupleType { public: unsigned bits; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    char field_c[4];
    TupleType type;
    char field_14[0x1c];
    Tuple *src;
    static Tuple *FindUse(Tuple *, Tuple **);
};

int SzoRemoveOpImp(Tuple *, int, TupleType *);

// Keep the use and operand live across the shift test.
__declspec(noinline) int SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}

// @ 0x10141b80 forced 0,2,8,10,11,3,4,5,6,9,1,7; reg t ebx; swap 12
int SmdRemoveOpCausesPartialRegStall(Tuple *t)
{
    // The two out parameters share a stack word; only the size survives FindUse.
    union { TupleType type; Tuple *operand; };
    if (SzoRemoveOpImp(t, 0, &type))
        return 0;
    unsigned short size = type.bits & 0xfff;
    if (size >= 4)
        return 0;
    Tuple *use = Tuple::FindUse(t, &operand);
    if (!use)
        return 0;
    if ((use->opcode == 0x537 || use->opcode == 0x530 || SmdOpcodeIsShift(use)) &&
        operand == use->src->next)
        return 0;
    unsigned short useSize = 0xfff;
    useSize &= operand->type.bits;
    return size < useSize;
}
