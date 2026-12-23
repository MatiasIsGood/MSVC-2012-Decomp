// build: /O2
// Vectorize_ShallowCopyDoLoop: shallow-copy one vectorizer tuple into another.
#include <string.h>

struct tagSYM;
struct tagCALLGRAPHNODE;
struct VectorInfo;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char pad_0e[2];
    TupleType type;             // 0x10
    char pad_14[0x10];
    tagSYM *sym;                // 0x24
    char pad_28[8];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    char pad_38[4];
    VectorInfo *field_3c;       // 0x3c

    static Tuple *__fastcall Copy(Tuple *t, int pool);
};

struct VectorInfo {
    Tuple *field_0;             // 0x00
    Tuple *field_4;             // 0x04
    Tuple *field_8;             // 0x08
    Tuple *field_c;             // 0x0c
    Tuple *field_10;            // 0x10
    Tuple *field_14;            // 0x14
    Tuple *field_18;            // 0x18
    Tuple *field_1c;            // 0x1c
    Tuple *field_20;            // 0x20
    char pad_24[0xc];
    unsigned field_30;          // 0x30
    Tuple *field_34;            // 0x34
    unsigned char field_38;     // 0x38
    unsigned char field_39;     // 0x39
    char pad_3a[2];
    Tuple *field_3c;            // 0x3c
    Tuple *field_40;            // 0x40
    unsigned char field_44;     // 0x44
    char pad_45[0x1b];
    void *field_60;             // 0x60
    void *field_64;             // 0x64
    char pad_68[0xc];
    Tuple *field_74;            // 0x74
    Tuple *field_78;            // 0x78
    Tuple *field_7c;            // 0x7c
    char pad_80[0x38];
    void *field_b8;             // 0xb8
    void *field_bc;             // 0xbc
};

struct BitVector {
    void *field_0;
    unsigned char field_4;      // 0x04
};

extern __declspec(thread) int tls_f5bc;
extern __declspec(thread) int tls_1073c;

void *__fastcall BvAllocPbv(int);
void __fastcall SbvCopy(void *, void *);
void *__fastcall getmem(unsigned, unsigned);

// @ 0x101aa110 open 81% layout: the profile's block order (the f_c copy out-of-line, the deep-copy cold), then regalloc (src/dst in edi/esi here vs edx/edi) and a 4-byte frame pad (sub esp,8 vs 0xc); /O2 is the build that matches best
void __fastcall Vectorize_ShallowCopyDoLoop(Tuple *src, Tuple *dst)
{
    if (src->field_3c->field_0)
        dst->field_3c->field_0 = Tuple::Copy(src->field_3c->field_0, 0);
    if (src->field_3c->field_4)
        dst->field_3c->field_4 = Tuple::Copy(src->field_3c->field_4, 0);
    if (src->field_3c->field_14)
        dst->field_3c->field_14 = Tuple::Copy(src->field_3c->field_14, 0);
    if (src->field_3c->field_1c)
        dst->field_3c->field_1c = Tuple::Copy(src->field_3c->field_1c, 0);
    if (src->field_3c->field_c)
        dst->field_3c->field_c = Tuple::Copy(src->field_3c->field_c, 0);
    if (src->field_3c->field_20)
        dst->field_3c->field_20 = Tuple::Copy(src->field_3c->field_20, 0);
    if (src->field_3c->field_74)
        dst->field_3c->field_74 = Tuple::Copy(src->field_3c->field_74, 0);
    if (src->field_3c->field_78)
        dst->field_3c->field_78 = Tuple::Copy(src->field_3c->field_78, 0);
    if (src->field_3c->field_7c)
        dst->field_3c->field_7c = Tuple::Copy(src->field_3c->field_7c, 0);
    dst->field_3c->field_44 = 1;
    dst->field_3c->field_30 = tls_f5bc++;
    dst->field_3c->field_38 = src->field_3c->field_38;
    dst->field_3c->field_39 = src->field_3c->field_39;
    dst->field_3c->field_3c = src->field_3c->field_3c;
    dst->field_3c->field_40 = src->field_3c->field_40;
    dst->field_3c->field_8 = src->field_3c->field_8;
    dst->field_3c->field_18 = src->field_3c->field_18;
    dst->field_3c->field_10 = src->field_3c->field_10;
    dst->field_3c->field_b8 = src->field_3c->field_b8;
    dst->field_3c->field_34 = src->field_3c->field_34;
    BitVector *bv1 = (BitVector *)BvAllocPbv(0);
    bv1->field_4 = 0;
    BitVector *bv2 = (BitVector *)BvAllocPbv(0);
    bv2->field_4 = 0;
    SbvCopy(bv1, src->field_3c->field_60);
    SbvCopy(bv2, src->field_3c->field_64);
    dst->field_3c->field_60 = bv1;
    dst->field_3c->field_64 = bv2;
    if (tls_1073c == 2) {
        if (src->field_3c->field_38) {
            dst->field_3c->field_b8 = getmem(0, 0x50);
            memcpy(dst->field_3c->field_b8, src->field_3c->field_b8, 0x50);
        }
        dst->field_3c->field_bc = getmem(0, 0x50);
        memcpy(dst->field_3c->field_bc, src->field_3c->field_bc, 0x50);
    }
}
