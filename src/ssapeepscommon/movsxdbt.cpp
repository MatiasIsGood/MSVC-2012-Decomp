#include "ssa.h"
#include "accessors.h"

CHECKED_READ(field_14)

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    void *list;                     // 0x08
};
extern __declspec(thread) SsaDefUses *tls_114cc;

struct RegInfo {
    char pad[8];                    // 0x00
    unsigned char kind;             // 0x08
    char pad9[3];                   // 0x09
    unsigned field_c;               // 0x0c
};

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);

// Remove a movsxd that feeds a bit test when the bit base has a known opcode.
// The first source must be defined by opcode 0x13b from a kind-7 leaf with a
// single use; the second definition selects which extra checks are needed.
// @ 0x101aa830 open 92% regalloc: the original spills t and keeps first/second/def2 in ebx/edi/esi and splits the opcode checks into a second block; the build keeps t in ebx and merges them
int __fastcall PpSsaRemoveMovSxdBeforeBt(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *next = src->next;
    Tuple *def1;
    Tuple *def2;
    Tuple *first = PpSsaFindDef(src, &def1);
    Tuple *second = PpSsaFindDef(next, &def2);

    if (!first || !second)
        return 0;
    if (first->opcode != 0x13b)
        return 0;
    if (first->src->kind != 7)
        return 0;
    if (tls_114cc[Read_field_14(def1) >> 2].count != 1)
        return 0;

    unsigned op = second->opcode;
    if (op == 0x71) {
        // accepted without further checks
    } else if (op <= 0x15a) {
        return 0;
    } else if (op > 0x15d) {
        if (op > 0x162)
            return 0;
        if (op <= 0x15f)
            return 0;
    } else {
        if (second->src->kind != 1)
            return 0;
        RegInfo *reg = (RegInfo *)second->src->reg;
        if (!reg || reg->kind != 1)
            return 0;
        if (tls_114cc[Read_field_14(def2) >> 2].count != 1)
            return 0;
    }

    PpSsaTupReplaceSrc(t, next, second->src);

    RegInfo *r1 = (RegInfo *)first->dst->reg;
    RegInfo *r2 = (RegInfo *)second->src->reg;
    if (r1->field_c == r2->field_c) {
        first->dst->reg = def2->reg;
        t->src->reg = def2->reg;
    }
    *out = t->prev;
    return 1;
}
