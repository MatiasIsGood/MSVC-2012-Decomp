#include <stddef.h>
#include "accessors.h"

CHECKED_READ(opcode)

struct tagSYMBOL {
    char pad[0x20];
    unsigned number;                 // +0x20
};

// The register operand record.
struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[3];
    tagSYMBOL *sym;                  // +0xc
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    volatile unsigned char kind;     // 0x0c
    char pad[0x1c];
    tagSYM *reg;                     // 0x28
    char pad2[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
};

int __fastcall PpSsaMdSubstWorthIt(Tuple *t, Tuple *other);

// Return true when a register number is one of the "safe" classes.
static int reg_class(unsigned n)
{
    if (n < 5)
        return 1;
    if (n <= 0x10)
        return 2;
    if (n <= 0x77)
        return 3;
    if (n <= 0x7f)
        return 1;
    if (n - 0x98 <= 7)
        return 1;
    return 3;
}

// @ 0x100755c0 open 60% layout: the profiled build moves the register-class comparisons into a cold block at 0x102ceea0; ours keeps them inline
int __fastcall PpSsaMdRegCopySubstWorthIt(Tuple *a, Tuple *b, Tuple *c)
{
    if (c->kind != 1)
        return 0;
    tagSYM *cr = c->reg;
    if (!cr || Read_opcode(cr) != 1)
        return 0;
    if (b->kind != 1)
        return 0;
    tagSYM *br = b->reg;
    if (!br || Read_opcode(br) != 1)
        return 0;
    if (cr == br)
        return 0;
    Tuple *dst = a->dst;
    if (dst && dst->kind == 1 && dst->reg) {
        if (cr == dst->reg)
            return 1;
    }
    if (!PpSsaMdSubstWorthIt(a, b))
        return 0;
    unsigned bn = br->sym->number;
    unsigned cn = cr->sym->number;
    int bc = reg_class(bn);
    int cc = reg_class(cn);
    if (bc == 2)
        return 1;
    if (bc == 3 && cc == 2)
        return 0;
    if (cc == 3)
        return 0;
    return 1;
}
