// build: /GS
#include "accessors.h"
CHECKED_READ(reg)
// Folds a packed floating-point operation on two vector constants into a load of the folded constant.
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; double doubles[4]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TyBaseType Base() const { return (TyBaseType)(bits >> 12 & 0x1f); }
    unsigned short Size() const { return bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;
    unsigned field_14;
    Tuple *def;
    unsigned field_1c;
    int field_20;
    int field_24;
    union {
        tagSYM *reg;
        __int64 value;
        struct { int field_28; tagBLOCK *blk; };
        struct { int low; int high; };
    };
    Tuple *src;
    Tuple *dst;
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9[0x17];
    unsigned number;
};
struct tagSYMBOL *PpSsaIsVectorConstant(Tuple *, tagYMMVALTYPE *);
int PpSsaPackedFpConstFold(Tuple *, tagYMMVALTYPE *, tagYMMVALTYPE *, tagYMMVALTYPE *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
unsigned long MapOpcode(unsigned long);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
// @ 0x101adda0 forced 0,32,33,1/2,3,4,5,6,7,8,9,10,11,12,17,13,14,15,19,16,18,20,21,22,23,24,25,26,27,29,30,31,28; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad
int PpSsaPackedFloatOp(Tuple *t, Tuple **out)
{
    tagYMMVALTYPE first, second, result;
    unsigned size = (unsigned short)t->type.bits & 0xfff;
    if (!PpSsaIsVectorConstant(t->src, &first))
        return 0;
    if (!PpSsaIsVectorConstant(t->src->next, &second))
        return 0;
    if (PpSsaPackedFpConstFold(t, &result, &first, &second))
        return 0;
    Tuple *value = MscMakeVectorConstTuple(TupleType(t->dst->type.Base(), size), (unsigned char *)&result);
    if (t->dst->kind != 1 || !t->dst->reg || t->dst->reg->kind != 1)
        return 0;
    switch (t->opcode) {
    case 4: case 0x77: case 0x164: case 0x29f:
        t->opcode = MapOpcode(0x13c);
        break;
    case 5: case 0x78: case 0x165: case 0x2a0:
        t->opcode = MapOpcode(0x13d);
        break;
    case 0x2d6: case 0x309: case 0x347: case 0x3dc:
        t->opcode = MapOpcode(0x326);
        break;
    case 0x2d7: case 0x30a: case 0x348: case 0x3dd:
        t->opcode = MapOpcode(0x327);
        break;
    }
    SsaRemoveAllUses(t);
    Tuple::RemoveSrc(t, t->src->next);
    Tuple::RemoveSrc(t, t->src);
    Tuple::PrependSrc(t, value);
    SsaAddAllUses(t);
    *out = t->def;
    return 1;
}
