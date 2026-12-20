// Find the add/sub tuple that increments a symbol.
#include "tuple.h"

struct AddSubUse {
    int field_0;
    Tuple *add;                     // +4
};

struct tagSYM {
    char field_0[0x5c];
    AddSubUse *uses;                // +0x5c
};

struct AddSubHead {
    char field_0[0x18];
    Tuple *candidate;               // +0x18
};

struct LeafFields {
    char field_0[0x30];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

// @ 0x10158a40 open 100% regalloc: the original saves edi later and keeps the found tuple in a different register; this build emits an early push edi and a different cold-block order and is six bytes longer
Tuple *LoptFindIncrementAddSub(tagSYM *sym)
{
    AddSubUse *use = sym->uses;
    if (use->field_0 != 0)
        return 0;
    Tuple *add = use->add;
    if (add->opcode != 0x510)
        return 0;
    Tuple *sub = ((AddSubHead *)add)->candidate;
    if (sub->opcode != 0x52c && sub->opcode != 0x52d)
        return 0;
    if (Tuple::CmpLeafs(((LeafFields *)sub)->dst, ((LeafFields *)add)->src) ||
        Tuple::CmpLeafs(((LeafFields *)add)->dst, ((LeafFields *)sub)->src))
        return 0;
    return sub;
}
