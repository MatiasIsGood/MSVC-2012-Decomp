// @ 0x100cc9a0 open 8% other: only the prologue's EquivType chain and the first symbol/equiv walk are reproduced; the bit extraction body (MakeReg/MakeTmpReg/MakeUnary/MakeBinary/LoMoveOpcode/Sbv* paths and the 672-byte cold area) is not
// ExtractSubreg: pulls the sub-register bits out of a value into a bit vector.
struct tagBV;
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int line;
    union { tagSYM *sym; unsigned char size; };  // 0x24
    union { int field_28; tagSYM *reg; };        // 0x28
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};
struct tagSYM {
    unsigned type;                  // 0x00
    char field_4[4];
    unsigned char storage;          // 0x08
    unsigned char flags_9;          // 0x09
    unsigned char flags_a;          // 0x0a
    unsigned char flags_b;          // 0x0b
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    unsigned field_14;
    void *definition;               // 0x18
    unsigned field_1c;
    unsigned long number;           // 0x20
    long size;                      // 0x24
    long offset;                    // 0x28
    long frameOffset;               // 0x2c
    char field_30[8];
    unsigned *field_38;            // 0x38
    tagSYM *field_3c;              // 0x3c
};

extern TupleType g_103e7370, g_103e736c, g_103e7368;
extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern TupleType g_103e8168, g_103e8198;

int __fastcall EquivType(TupleType *a, TupleType *b);
void __fastcall Init(void *out, int a, int b, int c);
Tuple *__fastcall MakeReg(int opcode, TupleType type, tagSYM *reg, Tuple *where);
Tuple *__fastcall MakeTmpReg(TupleType type);
int __fastcall LoMoveOpcode(TupleType type);
Tuple *__fastcall MakeUnary(int opcode, Tuple *dst, TupleType type, Tuple *src, void *insert, Tuple *where);
Tuple *__fastcall MakeBinary(int opcode, Tuple *dst, TupleType type, Tuple *src1, Tuple *src2, void *insert,
                             Tuple *where);
Tuple *__fastcall MakeIntConst(TupleType type, int value);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
int __fastcall SbvTestBit(void *bv, unsigned long bit);
void __fastcall SbvClrBit(void *bv, unsigned long bit);
void __fastcall SbvSetBit(void *bv, unsigned long bit);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
int __fastcall MapOpcode(unsigned long opcode);
Tuple *__fastcall LoMOVorLEA(Tuple *t);
void __fastcall InsertBefore(Tuple *where, Tuple *t);

void __fastcall ExtractSubreg(Tuple *t, tagBV *bv1, tagBV *bv2)
{
    Tuple *leaf = t->src;
    TupleType *type = &leaf->type;
    unsigned sizeMask = 0xfff;
    unsigned regSize = 0xe;

    if (!EquivType(type, &g_103e7370) &&
        !EquivType(type, &g_103e736c) && !EquivType(type, &g_103e7368)) {
        unsigned cls = (type->bits >> 0xc) & 0x1f;
        if (cls != 0xc && cls != 0xd && cls != regSize && ((1 << cls) & 0x1e) != 0) {
            tagSYM *sym = leaf->sym;
            unsigned sub = type->bits & sizeMask;
            tagSYM *base = sym->base;
            tagSYM *node = base->field_3c;
            if (!node)
                node = base->nextEquiv;
            for (; node; node = node->nextEquiv) {
                if (node->size <= (long)regSize)
                    break;
            }
            if (node) {
                SbvClrBit(bv2, *node->field_38);
                SbvClrBit(bv2, *sym->field_38);
            }
            (void)sub;
        }
    }
}
