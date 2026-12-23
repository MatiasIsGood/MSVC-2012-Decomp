// Turning a test against a power of two into a bit test (finlower.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    // The size is read as 16 bits, as in the original.
    __forceinline int Size() const { return *(const unsigned short *)&bits & 0xfff; }
};
extern TupleType g_103fa64c;        // the type of the bit's number

struct tagSYM {
    unsigned char field_0[0x64];
};

#pragma pack(push, 1)
class Tuple;
struct Label {
    unsigned char field_0[0x37];
    Tuple *tuple;                   // 0x37
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 7 a constant, 0x11 a branch, 0x19 and 0x1a the ends of code
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned char field_14[0x24 - 0x14];
    Label *label;                   // 0x24
    unsigned __int64 value;         // 0x28
    Tuple *src;                     // 0x30
    unsigned char field_34[8];
    int condition;                  // 0x3c

    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *src, Tuple *by);
};

struct ThreadState {
    unsigned char field_0[0x113ec];
    tagSYM *registers;              // 0x113ec
};
extern __declspec(thread) ThreadState tls_8;

int LoCheckCCLiveness(Tuple *t);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);
unsigned long MapOpcode(unsigned long opcode);

enum { REG_FLAGS = 0x161, REG_CARRY = 0x16a };

static __forceinline bool IsPowerOf2(unsigned __int64 value)
{
    return value > 0 && (value & (value - 1)) == 0;
}

static __forceinline bool IsConditional(Tuple *t)
{
    return t->condition || t->opcode == 0x54d ||
           t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f &&
               t->opcode != 0x6ae && t->opcode != 0x6af;
}

// @ 0x10196c20 open 92% regalloc: with speed off and the profile counts entry=1000 bi@25.0=0:0:0 fill forced the loop that counts the bits keeps its test at the top, as in the original; left: the thread block, kept in a register here and looked up again there, and the test of the value against zero, which the original makes against the register of the zero bit count
void LoTestToBitTestPeep(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != 1)
        return;
    // volatile, and the assumption: the original reads the kind into a register before it compares it.
    unsigned char kind = *(volatile unsigned char *)&src->next->kind;
    __assume(kind <= 0x1f);
    if (kind != 7)
        return;
    if (src->type.Size() == 1)
        return;
    int bit = 0;
    unsigned __int64 value = src->next->value;
    if (!IsPowerOf2(value))
        return;
    while (value >>= 1)
        bit++;
    Tuple *user;
    for (user = t->next;; user = user->next) {
        if (!user)
            return;
        if (user->kind == 0x1a || user->kind == 0x19)
            break;
        if (!(user->flags & 1))
            continue;
        if (Tuple::FindSrcRegInterf(user, &tls_8.registers[REG_FLAGS])) {
            if (user->kind == 0x11 && IsConditional(user)) {
                if (LoCheckCCLiveness(user->src->label->tuple->next) || LoCheckCCLiveness(user->next))
                    return;
            }
            // Zero and not zero become carry clear and set.
            switch (CCPTupCondcode(user)) {
            case 1:
                CCPChangeCC(user, 0xa);
                break;
            case 2:
                CCPChangeCC(user, 7);
                break;
            default:
                return;
            }
            if (user->kind == 0x1a || user->kind == 0x19)
                return;
            break;
        }
        if (Tuple::FindDstRegInterf(user, &tls_8.registers[REG_CARRY]))
            return;
    }
    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(g_103fa64c, bit));
    t->opcode = MapOpcode(0x12);
}
