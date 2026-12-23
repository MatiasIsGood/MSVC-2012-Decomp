// build: /GS
// @ 0x10171e80 open 88% layout: the profile puts the float-constant path after the epilogue and the uses loop first, and the frame is 4 bytes bigger (padding); registers also differ (total stays in edx in the original)
// Whether a store chain can be turned into a broadcast: every use of the first store's
// definition has to be a copy of a single element or a compare against a float constant.
#include <string.h>

struct tagSYM;
class TupleType {
    void Init(int, unsigned short, int);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    unsigned defFlags : 2;          // 0x14
    unsigned defNo : 30;
    Tuple *def;                     // 0x18
    unsigned field_1c_lo : 4;       // 0x1c
    unsigned field_1c_hi : 28;
    unsigned short line;            // 0x20
    short field_22;
    tagSYM *sym;                    // 0x24
    union { tagSYM *reg; unsigned pas; };   // 0x28
    tagSYM *indirect;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long field_38;
    unsigned char field_3c;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
struct Chaintbl {
    int rows;
    int cols;
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int row;                        // 0xb4
    int field_b8;
    Tuple *end[10];                 // 0xbc
    Tuple *last;                    // 0xe4
    int field_e8[9];
    Tuple *packed[10];              // 0x10c
    Tuple *result;                  // 0x134
};
struct SsaUse {
    Tuple **slot;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
struct ThreadState {
    char pad_0[0x114cc];
    SsaDefUses *ssaDefUses;         // 0x114cc
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

int PpSsaIsBroadcast(Tuple *, int);
int MscIsTupCopy(Tuple *);
int MscIsFloatOrVectorConstant(Tuple *, void *);

int __fastcall PpSsaCanBroadcast(Tuple *tuple, Chaintbl &chain)
{
    Tuple *t = tuple;
    Chaintbl *tbl = &chain;
    int total = tbl->total;
    if (total >= 0x20) {
        Tuple *dst = t->dst;
        if (dst->kind == 1) {
            unsigned number = dst->reg->number;
            if ((number >= 0x70 && number <= 0x7f) || (number >= 0x90 && number <= 0x15f)) {
                if (RegAttrib[number] & 1)
                    return 0;
            }
        }
    }
    if (PpSsaIsBroadcast(t, total))
        return 1;
    if (MscIsTupCopy(t)) {
        union { unsigned char bytes[0x20]; __int64 quads[4]; } value;
        int size = MscIsFloatOrVectorConstant(t->src, &value);
        if (size >= total) {
            int elem = tbl->elemSize;
            while (elem < total) {
                if (memcmp(&value, &value.bytes[elem], tbl->elemSize) != 0)
                    break;
                elem += tbl->elemSize;
            }
            if (elem == total)
                return 1;
        }
    }
    {
        SsaDefUses *uses = tls_0.ssaDefUses;
        unsigned index = t->dst->defNo;
        if (!uses[index].count)
            return 1;
        SsaUse *list = uses[index].list;
        for (unsigned i = 0; i < uses[index].count; i++) {
            Tuple *use = list[i].use;
            if (use->opcode == 0x52a)
                return 0;
            if (MscIsTupCopy(use) && use->dst->kind == 1 && use->src->kind == 1)
                continue;
            if (use->opcode == 0x529)
                continue;
            unsigned size = (unsigned short)(*list[i].slot)->type.bits & 0xfff;
            if (size > tbl->elemSize)
                return 0;
        }
    }
    return 1;
}
