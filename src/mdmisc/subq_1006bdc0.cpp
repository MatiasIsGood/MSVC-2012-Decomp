// @ 0x1006bdc0 open 59% other: the 2012 body inlines MdmGenRegRestore/MdmRestoreIntReg/MdmRestoreFloatReg and the managed restore path; only the int/float restore loops are reproduced
// RestoreCallees: restore the callee-saved registers the function used, in the reverse order of their saves.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa808;        // the type of an address
extern TupleType g_103fa818;        // the type of a vector register

// An entry of the table of physical registers.
struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;           // 0x20
    unsigned char field_24[8];
    int encoding;                   // 0x2c: the number the instruction set gives it
    unsigned char field_30[0x64 - 0x30];
};
extern __declspec(thread) tagSYM *tls_113f4;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 1 a register
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x18 - 0xe];
    Tuple *previous;                // 0x18
    unsigned char field_1c[0x28 - 0x1c];
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int displacement;               // 0x38

    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long displacement, Tuple *base,
                            Tuple *index, unsigned pas, unsigned char alignment);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static Tuple *ReplaceDst(Tuple *t, Tuple *leaf, Tuple *by);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *leaf, Tuple *by);
    static Tuple *Volatilize(Tuple *t, int flag);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x18];
    Tuple *first;                   // 0x1c
};

struct FrameInfo {
    unsigned char field_0[0x34];
    int field_34;                   // 0x34
};

struct tagFUNC {
    unsigned char field_0[8];
    tagBLOCK *blocks;               // 0x08
    unsigned char field_c[0x2c - 0xc];
    FrameInfo *field_2c;            // 0x2c
    unsigned char field_30[0x4c - 0x30];
    long field_4c;                  // 0x4c
    unsigned char field_50[0x5c - 0x50];
    unsigned char field_5c;         // 0x5c: bit 0: the frame is addressed from field_78
    unsigned char field_5d[0x70 - 0x5d];
    char *field_70;                 // 0x70
    tagSYM *field_74;               // 0x74
    tagSYM *field_78;               // 0x78
    unsigned char field_7c[0x98 - 0x7c];
    int field_98;                   // 0x98
    unsigned char field_9c;
    unsigned char field_9d;         // 0x9d
    unsigned char field_9e;         // 0x9e
    unsigned char field_9f[0xa8 - 0x9f];
    int field_a8;                   // 0xa8
    unsigned long savedEarly;       // 0xac: registers the code saves with moves of its own
    unsigned char field_b0[8];
    long field_b8;                  // 0xb8
    unsigned char field_bc[4];
    long field_c0;                  // 0xc0
    unsigned char field_c4[0xe4 - 0xc4];
    unsigned long field_e4;         // 0xe4
    unsigned long field_e8;         // 0xe8
};

extern int RegAttrib[];
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int size);
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *, int);
Tuple *__fastcall RestoreCalleesManaged(tagFUNC *, Tuple *, int);

enum { REG_SP = 5, REG_BP = 6 };

// An offset from the stack pointer as an offset from the register the frame is addressed from.
static __forceinline long FrameDisplacement(tagFUNC *func, unsigned long base, int offset)
{
    int displacement;
    if ((func->field_e8 & 0x4000000) && base == REG_BP) {
        displacement = offset - func->field_c0;
    } else if (base != REG_SP) {
        displacement = offset - func->field_b8;
        if (!(func->field_e4 & 0x80000) && (func->field_5c & 1) && !(func->field_e4 & 0x1000) &&
            !(func->field_e8 & 0x100))
            displacement -= func->field_4c;
    } else {
        displacement = offset;
    }
    return displacement;
}

static __forceinline Tuple *FrameSlot(tagFUNC *func, int offset, const TupleType &type)
{
    tagSYM *frame = func->field_5c & 1 ? func->field_78 : func->field_74;
    unsigned long base = frame->number;
    Tuple *pointer = Tuple::MakePhysReg(base, g_103fa808);
    return Tuple::MakeIndir(0x4fe, type, 0, FrameDisplacement(func, base, offset), pointer, 0, 6, 0xff);
}

// A register's bit in savedEarly: those numbered above 16 have the upper half.
static __forceinline unsigned long RegisterBit(unsigned long reg)
{
    int high = reg > 16 ? 16 : 0;
    __assume(high >= 0);
    return 1 << (tls_113f4[reg].encoding + high);
}

__forceinline Tuple *MdmRestoreFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset)
{
    Tuple *slot = FrameSlot(func, offset, g_103fa818);
    if (func->savedEarly & RegisterBit(reg)) {
        Tuple *t = Tuple::FindNextOpcode(func->blocks->next->first, 0x141);
        for (; t; t = Tuple::FindNextOpcode(t, 0x141)) {
            Tuple *dst = t->dst;
            if (dst->kind == 1 && dst->reg && dst->reg->kind == 1 &&
                dst->reg == &tls_113f4[MscGetCorrespondingXMMRegister(&tls_113f4[reg], 1)->number])
                break;
        }
        if (t) {
            Tuple::ReplaceSrc(t, t->src, slot);
            return where;
        }
    }
    Tuple *xmm = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(&tls_113f4[reg], 1)->number, g_103fa818);
    return Tuple::MakeUnary(0x141, g_103fa818, xmm, slot, Tuple::InsertAfter, where);
}

__forceinline Tuple *MdmRestoreIntReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset)
{
    Tuple *slot = FrameSlot(func, offset, g_103fa808);
    if (func->savedEarly & RegisterBit(reg)) {
        Tuple *t = Tuple::FindNextOpcode(func->blocks->next->first, 0x7e);
        for (; t; t = Tuple::FindNextOpcode(t, 0x7e)) {
            Tuple *dst = t->dst;
            // volatile: the original reads the kind into a register, and the register's symbol a second time.
            unsigned char kind = *(volatile unsigned char *)&dst->kind;
            __assume(kind <= 0x1f);
            if (kind == 1 && dst->reg && dst->reg->kind == 1 && *(tagSYM *volatile *)&dst->reg == &tls_113f4[reg])
                break;
        }
        if (t) {
            Tuple::ReplaceSrc(t, t->src, slot);
            Tuple::Volatilize(t, 1);
            return where;
        }
    }
    Tuple *gpr = Tuple::MakePhysReg(reg, g_103fa808);
    return Tuple::Volatilize(Tuple::MakeUnary(0x7e, g_103fa808, gpr, slot, Tuple::InsertAfter, where), 1);
}

Tuple *LoMakePopReg(int reg, Tuple *where);
unsigned long MapOpcode(unsigned long opcode);

static __forceinline Tuple *MdmMakePopReg(int reg, Tuple *where)
{
    Tuple *t = LoMakePopReg(reg, where);
    t->opcode = MapOpcode(0x80);
    return t;
}

struct REGTEMP {
    unsigned char field_0[9];
    unsigned char field_9;      // 0x9
};

Tuple *__fastcall RestoreCallees(tagFUNC *f, Tuple *where, int count)
{
    int r;
    int idx;
    int n;

    if (f->field_e4 & 0x80000)
        return RestoreCalleesManaged(f, where, count);
    n = 0x10;
    for (r = 0x10, idx = 0x640; r >= 1; r--, idx -= 0x64) {
        REGTEMP *t = (REGTEMP *)((char *)tls_113f4 + idx);
        if ((RegAttrib[r] & 3) != 1)
            continue;
        if ((t->field_9 & 0x10) != 0)
            continue;
        if (MdmIsOneOfFrameRegs(f, r))
            continue;
        if (count <= 0)
            continue;
        int e = f->field_9d - count;
        int add = ((unsigned char *)&f->field_9e)[e];
        int slot = f->field_98 + 1 + add;
        where = MdmRestoreIntReg(f, r, where, (int)(f->field_70 + slot * 8));
        count--;
    }
    for (r = 0; r < 0x10; r++) {
        idx = r * 0x64;
        if ((RegAttrib[r] & 3) != 1)
            continue;
        REGTEMP *t = (REGTEMP *)((char *)tls_113f4 + idx);
        if ((t->field_9 & 0x10) == 0)
            continue;
        int e = f->field_9d - count;
        int add = ((unsigned char *)&f->field_9e)[e];
        int slot = f->field_98 + 1 + add;
        where = MdmRestoreFloatReg(f, r, where, (int)(f->field_70 + slot * 8));
    }
    return where;
}
