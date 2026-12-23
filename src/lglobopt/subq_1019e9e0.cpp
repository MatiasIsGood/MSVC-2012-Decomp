// @ 0x1019e9e0 open 4%
// Global optimisation: whether a tuple can be turned into a packed (SIMD) operation (lglobopt.obj).

struct tagBV;
struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned char field_14[4];
    Tuple *prev;                    // 0x18
    unsigned char field_1c[8];
    union { int field_24; tagSYM *sym; };
    union { tagSYM *reg; int field_28; };
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);

int __fastcall LgoCheckNConvertToPackedOperation(Tuple *t, tagBV *bv, tagBV *bv2, tagBV *bv3, Tuple **out)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    tagSYM *r = MscGetCorrespondingXMMRegister(dst->reg, 0);

    if (r == 0)
        return 0;
    if (src->opcode != 0x4f6)
        return 0;
    *out = src;
    return 1;
}
