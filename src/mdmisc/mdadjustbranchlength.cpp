// Makes a short branch long when its target is out of reach; returns how much it grew.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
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
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x36]; unsigned char field_36 : 5; unsigned char comdat : 1; };
struct tagSECTION { char field_0[0x24]; unsigned char number; char field_25[7]; tagSYMBOL *symbol; };
struct tagSYM { char field_0[0xc]; tagSYMBOL *function; char field_10[8]; long offset; char field_1c[0x18]; unsigned char kind; char field_35[2]; tagSECTION *section; };
#pragma pack(pop)
struct tagFUNC;
int to_be_emitted(tagSYMBOL *, int);
unsigned long MapOpcode(unsigned long);
int csize(tagFUNC *, Tuple *);
static __forceinline bool FitsByte(long value)
{
    if (value > 0x7f)
        return false;
    if (value < -0x80)
        return false;
    return true;
}
// @ 0x1011b7e0 forced 0,1,2,3,4,5,7,8,15,16,9,10,11,12,13,14,6; conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; frame align on; reg _label$1 esi; reg _target$1 edx
long MdAdjustBranchLength(Tuple **branch, long position, unsigned char section, long delta, tagSYMBOL *function)
{
    Tuple *t = *branch;
    Tuple *leaf = t->src;
    if (leaf->kind != 4)
        return 0;
    tagSYM *label = leaf->sym;
    if (label->kind != 3)
        return 0;
    tagSECTION *target = label->section;
    long distance = label->offset;
    if (target->number != section)
        distance += delta;
    distance -= position;
    if (function && label->function != function) {
        to_be_emitted(target->symbol, target->symbol->comdat);
        distance = 0x80;
    }
    if (FitsByte(distance))
        return 0;
    unsigned long opcode;
    switch (t->opcode) {
    case 0x100:
        opcode = 0xff;
        break;
    case 0x107:
        opcode = 0x103;
        break;
    case 0xff:
        return 0;
    case 0x103:
        return 0;
    default:
        return 0;
    }
    int oldSize = t->size;
    t->opcode = MapOpcode(opcode);
    t->size = (unsigned char)csize(0, t);
    return t->size - oldSize;
}
