// @ 0x1016c410 open 93% regalloc: frame 0x1c, the dstArg/srcArg stack slots and the call-temp registers differ; instructions and calls match
// Expands a strcpy/wcscpy intrinsic into a byte/word copy loop; returns the result copy (misc.obj).
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, int);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};
struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x10];
    Tuple *value;          // 0x18
};
struct tagFUNC;
tagSYMBOL *funcnewlabel(tagFUNC *);
extern TupleType g_103e8178, g_103e8174;
unsigned long MapOpcode(unsigned long);
void ChangeSDSUtoSDMU(Tuple *);

Tuple *MscStringCopy(tagFUNC *func, Tuple *t, int wide)
{
    TupleType ty = g_103e8178;
    int sz = 1;
    if (wide) {
        ty = g_103e8174;
        sz = 2;
    }
    Tuple *dstArg = t->src;
    Tuple *srcArg = dstArg->next;
    Tuple *res;
    Tuple *tmp;
    Tuple *top;
    Tuple *c;
    Tuple *ld;
    Tuple *p;
    Tuple *i2;
    Tuple *i1;
    Tuple *resultCopy;

    srcArg->sym->value->opcode = MapOpcode(0x510);
    ChangeSDSUtoSDMU(srcArg->sym->value);
    dstArg->sym->value->opcode = MapOpcode(0x510);
    ChangeSDSUtoSDMU(dstArg->sym->value);
    i1 = Tuple::MakeUnaryNoDst(0x510, t->type, dstArg, Tuple::InsertBefore, t);   // keeps the result: dst pointer
    res = t->dst;
    i1->dst = res;
    t->dst = 0;
    tmp = Tuple::MakeTmpVar(ty);
    top = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(t, top);
    ld = Tuple::MakeIndir(0x4fe, ty, 0, 0, srcArg, 0, 0, 0xff);
    p = Tuple::MakeUnary(0x510, ty, tmp, ld, Tuple::InsertBefore, t);
    ld = Tuple::MakeIndir(0x4fe, ty, 0, 0, dstArg, 0, 0, 0xff);
    p = Tuple::MakeUnary(0x510, ty, ld, p->dst, Tuple::InsertBefore, t);
    c = Tuple::MakeIntConst(srcArg->type, sz);
    i2 = Tuple::MakeTmpBinary(0x52c, srcArg->type, srcArg, c, Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x510, srcArg->type, srcArg, i2->dst, Tuple::InsertBefore, t);
    c = Tuple::MakeIntConst(dstArg->type, sz);
    i2 = Tuple::MakeTmpBinary(0x52c, dstArg->type, dstArg, c, Tuple::InsertBefore, t);
    Tuple::MakeUnary(0x510, dstArg->type, i2->dst, i2->dst, Tuple::InsertBefore, t);
    c = Tuple::MakeIntConst(ty, 0);
    i2 = Tuple::MakeTmpCompare(0x53d, ty, tmp, c, Tuple::InsertBefore, t);
    Tuple::MakeBranch(0x546, 2, top, i2->dst, i2, Tuple::InsertBefore, t);
    resultCopy = Tuple::Copy(res, 0);
    Tuple::InsertBefore(t, resultCopy);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return resultCopy;
}




