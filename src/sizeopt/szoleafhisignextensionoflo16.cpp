// Whether the high bits of a leaf only repeat the sign of its low sixteen bits.
#pragma pack(push, 4)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYPE_NONE };
enum TyFEAlign { ALIGN_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { __int64 number; struct { union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static __int64 FixIval(__int64, TupleType);
};
#pragma pack(pop)
struct tagSYM { char field_0[0x3a]; unsigned char field_3a : 1; unsigned char signExtended : 1; };
// @ 0x10142a60 forced 0,1,7,9,2,8,3,4,6,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int SzoLeafHiSignExtensionOfLo16(Tuple *leaf)
{
    switch (leaf->kind) {
    case 1:
    case 2:
        return leaf->sym->signExtended;
    case 7: {
        __int64 number = leaf->number;
        return (short)number == Tuple::FixIval(leaf->number, TupleType((TyBaseType)1, leaf->type.Size(), (TyFEAlign)0));
    }
    }
    return 0;
}
