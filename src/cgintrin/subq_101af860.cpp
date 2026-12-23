// @ 0x101af860 open 58% other: the tuple-building arms (Vex_Opcodes, MakeTernary 0x315, MakeBinary 0x1f9/0x1fc->0x3cb, MakeInstrNoSrc 0x111, MapOpcode 0x13f/0x329/0x239->0x3aa) are sketched from the cold listing in guessed order; the profile build has 673 cold bytes and the exact arms are unknown.
// CgiMMReplicateArg: replicates a vector/scalar argument of an intrinsic into
// the operands the machine instruction needs.

struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static int EquivType(const TupleType &a, const TupleType &b);
};
void Init(TupleType *out, int base, unsigned size, unsigned bits);

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};

enum tagMEMPOOL { MP_HEAP = 0 };

extern TupleType g_103fa5f4, g_103fa5f8, g_103fa5fc, g_103fa5c4;
extern unsigned long Vex_Opcodes[];

int CgiMMReplicateConstantArg(Tuple *t, Tuple *a, TupleType type, Tuple *b);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMoveOpcode(TupleType);
Tuple *Copy(Tuple *t, tagMEMPOOL pool);
Tuple *ChangeLeafType(Tuple *t, TupleType type);
Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *src, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeTernary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeInstrNoSrc(unsigned long op, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *MakeIntConst(TupleType, __int64);
Tuple *AppendDst(Tuple *t, Tuple *a);
Tuple *AppendSrc(Tuple *t, Tuple *a);
void Unlink(Tuple *t);
unsigned long MapOpcode(unsigned long op);
void InsertBefore(Tuple *, Tuple *);
void InsertAfter(Tuple *, Tuple *);

void __fastcall CgiMMReplicateArg(Tuple *t, Tuple *a, TupleType type, Tuple *b)
{
    TupleType narrow;
    Tuple *op, *x, *y, *reg;
    unsigned size, base;

    if (CgiMMReplicateConstantArg(t, a, type, b))
        return;
    Init(&narrow, type.BaseType(), 0x10, type.bits);
    size = b->type.bits & 0xfff;
    base = b->type.BaseType();
    if (((1u << base) & 0x1e) != 0) {
        if ((int)size >= 4)
            ;
    }
    if (((1u << b->type.BaseType()) & 0x1e) == 0 || (int)size < 4) {
        reg = LoMakeTmpVarReg(g_103fa5c4);
        op = MakeUnary((size == 2) + 0x15b, g_103fa5c4, reg, InsertBefore, b);
        b = op->dst;
        size = 4;
    }
    Init(&narrow, base, size, narrow.bits);
    unsigned long opcode = LoMoveOpcode(narrow);
    size = b->type.bits & 0xfff;

    if (!TupleType::EquivType(type, g_103fa5f4) && !TupleType::EquivType(type, g_103fa5f8)
        && !TupleType::EquivType(type, g_103fa5fc)) {
        x = ChangeLeafType(Copy(a->dst, MP_HEAP), narrow);
        op = MakeUnary(opcode, narrow, x, InsertBefore, b);
        y = ChangeLeafType(Copy(op->dst, MP_HEAP), g_103fa5f4);
        if (!TupleType::EquivType(type, g_103fa5f4) && !TupleType::EquivType(type, g_103fa5f8)
            && !TupleType::EquivType(type, g_103fa5fc)) {
            switch (size) {
            case 1:
                break;
            case 2:
                break;
            case 4:
                AppendDst(t, y);
                AppendSrc(t, y);
                if (!TupleType::EquivType(type, g_103fa5f4)) {
                    if ((type.bits & 0x1f000) == 0xc000) {
                        AppendSrc(t, MakeIntConst(g_103fa5c4, 0));
                    } else {
                        AppendSrc(t, y);
                    }
                }
                break;
            default:
                break;
            }
        }
    }
    AppendDst(t, y);
    AppendSrc(t, y);

    if ((type.bits & 0x1f000) == 0xd000 && (type.bits & 0xfff) <= 0x10) {
        if (!TupleType::EquivType(type, g_103fa5f4) && !TupleType::EquivType(type, g_103fa5f8)
            && !TupleType::EquivType(type, g_103fa5fc)) {
            t->opcode = MapOpcode(0x329);
            AppendDst(t, y);
            AppendSrc(t, b);
            Unlink(op);
        }
    }
    if (!TupleType::EquivType(type, g_103fa5f4) && !TupleType::EquivType(type, g_103fa5f8)
        && !TupleType::EquivType(type, g_103fa5fc)) {
        op = MakeBinary(0x1f9, narrow, y, y, InsertBefore, t);
        y = op->dst;
        if (!TupleType::EquivType(type, g_103fa5f4) && !TupleType::EquivType(type, g_103fa5f8)
            && !TupleType::EquivType(type, g_103fa5fc)) {
            op = MakeBinary(0x1fc, narrow, y, y, InsertBefore, t);
            y = op->dst;
        }
    }
    reg = ChangeLeafType(t->src->next, narrow);
    (void)reg;
}
