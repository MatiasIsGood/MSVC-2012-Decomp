// Recognising a shift-left-by-one pattern, SSA peepholes.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(type)

extern Tuple *__fastcall PpFindUniqueDefSequence(Tuple *t, Tuple *limit, Tuple **out, int *count, int flag);

struct SymKind {
    char pad_0[8];
    unsigned char kind;                             // 0x08
};

// @ 0x1019f650 open 97% other: the original feeds three differently flagged PpFindUniqueDefSequence calls and returns the surviving tuple through several early-exit blocks; this source has the same decisions but a different block order
Tuple *__fastcall PpIs1ShiftLeft(Tuple *t, Tuple *limit, Tuple **out, Tuple **out2, int *count)
{
    *count = 0;
    unsigned short base = (unsigned short)Read_type(t).bits;
    base &= 0xfff;
    Tuple *def = PpFindUniqueDefSequence(t, limit, out2, count, 0);
    if (!def)
        return 0;
    if (def->opcode != 0x288 || (Read_type(def).bits & 0xfff) != base)
        return 0;
    *out = def;
    Tuple *second = PpFindUniqueDefSequence(def, def->src, out2, count, 0);
    if (!second || second->opcode != 0x13b)
        return 0;
    Tuple *src = second->src;
    if (src->kind != 7 || src->field_28 != 1 || src->field_2c != 0)
        return 0;
    Tuple *next = def->src->next;
    if (next->kind != 1 || !next->field_28 || ((SymKind *)next->field_28)->kind != 1)
        return next;
    Tuple *third = PpFindUniqueDefSequence(def, next, out2, count, 1);
    if (third == def)
        return def->src->next;
    if (!third || third->opcode != 0x13b)
        return 0;
    return third->src;
}
