// A move of a register to itself for its zero extension, after a branch that already gives it (mdmisc.obj).
struct tagSYM;
class Tuple;

#pragma pack(push, 1)
struct LabelSym {
    unsigned char field_0[0x37];
    Tuple *label;                   // 0x37
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 0x11 a conditional branch, 0x1a a label
    unsigned char field_d[2];
    unsigned char condition;        // 0x0f: bits 0 to 4
    unsigned type;                  // 0x10: bits 0 to 11 the size in bytes
    unsigned char field_14[0x24 - 0x14];
    LabelSym *sym;                  // 0x24
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char field_38[4];
    Tuple *condSetter;              // 0x3c

    static int HasBranchLabel(Tuple *t);
    static void ReplaceBranchTarget(Tuple *branch, Tuple *label, int flag);
    static void RemoveLabel(Tuple *label);
    static void Remove(Tuple *t, int flag = 0);
};

unsigned char FgOnePathToLabel(Tuple *label);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int flag);

// The size in bytes, read as 16 bits as the original does.
#define SIZE_OF(t) (*(unsigned short *)&(t)->type & 0xfff)

// Whether a branch with this opcode makes its comparison itself.
static __forceinline int ComparesAndBranches(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d)
        return 0;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

static __forceinline int IsConditionalBranch(Tuple *t)
{
    return t->kind == 0x11 && (t->condSetter || ComparesAndBranches(t->opcode));
}

// @ 0x10140f50 open 91%
int MdmOptimizeRedundantMoveZero(Tuple *t)
{
    if (t->opcode != 0x2a4)
        return 0;
    Tuple *branch = t->next;
    if (!branch || !IsConditionalBranch(branch) || !Tuple::HasBranchLabel(branch))
        return 0;
    unsigned char condition = branch->condition & 0x1f;
    if (condition != 1 && condition != 2)
        return 0;
    Tuple *label = branch->src->sym->label;
    Tuple *move = condition == 1 ? label->next : branch->next;
    if (!move || move->opcode != 0x2b5)
        return 0;
    Tuple *a = t->src;
    if (a->kind != 1 || a->next->kind != 1 || a->reg != a->next->reg || SIZE_OF(a) != 8)
        return 0;
    Tuple *b = move->src;
    if (b->kind != 1 || b->next->kind != 1 || move->dst->kind != 1 || b->reg != b->next->reg ||
        b->reg != move->dst->reg)
        return 0;
    if (MscGetCorrespondingXMMRegister(b->reg, 0) != MscGetCorrespondingXMMRegister(a->reg, 0))
        return 0;
    if (condition == 1) {
        if (!FgOnePathToLabel(label))
            return 0;
        Tuple *next = move->next;
        if (next && next->kind == 0x1a) {
            Tuple::ReplaceBranchTarget(branch, next, 0);
            Tuple::RemoveLabel(label);
        }
    }
    Tuple::Remove(move);
    return 1;
}
