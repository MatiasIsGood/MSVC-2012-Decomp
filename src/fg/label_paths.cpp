#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x37];
    class Tuple *target;
    int field_3b;
    int references;
    int field_43;
    unsigned short flags;
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    Tuple *instruction;
    char field_14[0x10];
    LabelInfo *symbol;
    int field_28;
    LabelInfo *label;
    Tuple *src;
    char field_34[8];
    int field_3c;

    static int HasBranchLabel(Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void ReplaceJumpTableTarget(Tuple *, Tuple *, Tuple *);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *);
};

static __forceinline bool isBranch(Tuple *t)
{
    if (t->kind != 0x11 || t->field_3c)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || op == 0x627 || op >= 0x71d ||
        op == 0x63f || op == 0x6ae || op == 0x6af);
}

// @ 0x100b2ec0 forced 0,13,14,1,2,3,4,10,12,5,6,7,8,9/11; shrinkwrap off; reg t esi; speed off
void FgTransferLabelRefsNoRemove(Tuple *from, Tuple *to)
{
    for (;;) {
        Tuple *t = from->src;
        if (!t)
            return;
        t = t->instruction;
        if (!isBranch(t) || Tuple::HasBranchLabel(t))
            Tuple::ReplaceBranchTarget(t, to, 0);
        else
            Tuple::ReplaceJumpTableTarget(t, from, to);
    }
}

// @ 0x100b4840 open 87% frame: no EBP frame or push ecx/leave; the cold isBranch tests and the shared epilogue are placed differently.
unsigned char FgOnePathToLabel(Tuple *label)
{
    // Bit 0 of flags set: the label is not a single-path target. The % 2 spelling keeps the original's zero-extended word.
    if (label->label->flags % 2)
        return 0;
    if (label->label->references == 1) {
        Tuple *prev = Tuple::FindPrevLabelOrInstrBB(label);
        if (prev && (prev->kind == 0xf || (isBranch(prev) &&
            (!Tuple::HasBranchLabel(prev) || prev->src->symbol->target != label))))
            return 1;
    }
    return 0;
}
