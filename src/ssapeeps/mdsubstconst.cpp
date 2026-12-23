#include <stddef.h>
#include "accessors.h"

CHECKED_READ(type)

struct tagBLOCK;
class Tuple;

extern __declspec(thread) Tuple **tls_123e8;
extern __declspec(thread) Tuple **tls_11cd0;

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    volatile unsigned char kind;    // 0xc
    char pad[3];
    unsigned type;                  // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    char pad2[0x14];
    void *reg;                      // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *, int);
    void set_ssa_DefNo(unsigned);
};

int __fastcall CleanSsaProveDef1EqLeaf(Tuple *t, int leaf);
int __fastcall MdmCanReplaceImmedWithReg(Tuple *t, Tuple *leaf, unsigned type);
int __fastcall PpSsaMdSubstWorthIt(Tuple *t, Tuple *other);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *a, Tuple *b);

// @ 0x1013f7e0 open 74% other: the original's two TLS tables and shared cold return need whole-program knowledge of the callees
int __fastcall CleanSsaMdSubstConst(Tuple *t, tagBLOCK *a, Tuple *b, unsigned *values)
{
    for (unsigned i = 0; i < 0x21; i++) {
        unsigned leaf = values[i];
        if (leaf == 0xffffffffu)
            continue;
        if (leaf == 0)
            continue;
        unsigned ty = (unsigned short)Read_type(t) & 0xfff;
        if (!CleanSsaProveDef1EqLeaf(t, leaf)) {
            Tuple *candidate = tls_123e8[leaf];
            if (!MdmCanReplaceImmedWithReg(t, candidate, ty))
                continue;
            if (!PpSsaMdSubstWorthIt(t, candidate))
                continue;
            Tuple *copy = Tuple::Copy(candidate, 0);
            copy->field_14 &= ~3u;
            copy->set_ssa_DefNo(0);
            copy->prev = candidate;
            PpSsaTupReplaceSrc(t, candidate, copy);
            return 1;
        }
    }
    return 0;
}
