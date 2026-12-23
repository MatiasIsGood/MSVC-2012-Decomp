// Saving a callee-saved register to the frame and restoring it (mdmisc.obj).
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
    unsigned char field_d[0x28 - 0xd];
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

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

struct tagFUNC {
    unsigned char field_0[8];
    tagBLOCK *blocks;               // 0x08
    unsigned char field_c[0x4c - 0xc];
    long field_4c;                  // 0x4c
    unsigned char field_50[0x5c - 0x50];
    unsigned char field_5c;         // 0x5c: bit 0: the frame is addressed from field_78
    unsigned char field_5d[0x74 - 0x5d];
    tagSYM *field_74;               // 0x74
    tagSYM *field_78;               // 0x78
    unsigned char field_7c[0xac - 0x7c];
    unsigned long savedEarly;       // 0xac: registers the code saves with moves of its own
    unsigned char field_b0[8];
    long field_b8;                  // 0xb8
    unsigned char field_bc[4];
    long field_c0;                  // 0xc0
    unsigned char field_c4[0xe4 - 0xc4];
    unsigned long field_e4;         // 0xe4
    unsigned long field_e8;         // 0xe8
};

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int size);

enum { REG_SP = 5, REG_BP = 6 };

// An offset from the stack pointer as an offset from the register the frame is addressed from.
static __forceinline long FrameDisplacement(tagFUNC *func, unsigned long base, int offset)
{
    int displacement;
    if ((func->field_e8 & 0x4000000) && base == REG_BP) {
        displacement = offset - func->field_c0;
    } else {
        displacement = offset;
        if (base != REG_SP) {
            displacement -= func->field_b8;
            if (!(func->field_e4 & 0x80000) && (func->field_5c & 1) && !(func->field_e4 & 0x1000) &&
                !(func->field_e8 & 0x100))
                displacement -= func->field_4c;
        }
    }
    return displacement;
}

static __forceinline Tuple *FrameSlot(tagFUNC *func, int offset, const TupleType &type)
{
    unsigned long base = (func->field_5c & 1 ? func->field_78 : func->field_74)->number;
    Tuple *pointer = Tuple::MakePhysReg(base, g_103fa808);
    return Tuple::MakeIndir(0x4fe, type, 0, FrameDisplacement(func, base, offset), pointer, 0, 6, 0xff);
}

static __forceinline unsigned long RegisterBit(unsigned long reg)
{
    int high = reg > 16 ? 16 : 0;
    __assume(high >= 0);
    return 1 << (tls_113f4[reg].encoding + high);
}


// @ 0x101a30d0 forced 0,2,3,6,12,21,22,13,14,15,16,17,18,19,20,1/4,5,7,8,9,10,11; reg t416 eax; spill _pointer$1
Tuple *MdmSaveFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset)
{
    Tuple *slot = FrameSlot(func, offset, g_103fa818);
    if (func->savedEarly & RegisterBit(reg)) {
        Tuple *t = Tuple::FindNextOpcode(func->blocks->next->first, 0x141);
        for (; t; t = Tuple::FindNextOpcode(t, 0x141)) {
            Tuple *src = t->src;
            if (src->kind == 1 && src->reg && src->reg->kind == 1 &&
                src->reg == &tls_113f4[MscGetCorrespondingXMMRegister(&tls_113f4[reg], 1)->number])
                break;
        }
        if (t) {
            Tuple::ReplaceDst(t, t->dst, slot);
            Tuple::Volatilize(t, 1);
            return where;
        }
    }
    Tuple *xmm = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(&tls_113f4[reg], 1)->number, g_103fa818);
    return Tuple::Volatilize(Tuple::MakeUnary(0x141, g_103fa818, slot, xmm, Tuple::InsertAfter, where), 1);
}

// @ 0x101a0c90 forced 0,2,3,6,12,21,22,13,14,18,15,16,17,19,20,1/4,5,7,8,9,10,11; reg t417 eax; spill _pointer$1
Tuple *MdmRestoreFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset)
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

// @ 0x10103420 forced 0,2,3,6,12,22,23,13,14,15,19,16,17,18,20,21,1/4,5,7,8,9,10,11; spill _reg$1; reg t417 eax; reg _base$1 esi; reg _pointer$1 ebx; reg _slot$1 ebx; prio _slot$1 first; reg k16 ecx; reg t404#1 edx; reg t390 edx; reg t391 ecx
Tuple *MdmRestoreIntReg(tagFUNC *func, unsigned long reg, Tuple *where, int offset)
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
