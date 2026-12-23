#include "tuple.h"

struct tagSYM {
    char field_0[8];
    union {
        int field_8;
        struct {
            unsigned char byte_8;
            unsigned char flags;
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    char field_c[0xc];
    Tuple *field_18;              // the tuples of the symbol's definition
};

Tuple *SduReplicateDeftree(Tuple *leaf, Tuple *user, Tuple **first, Tuple **last);

static __forceinline bool HasDefinition(Tuple *p)
{
    return p && ((1u << p->kind) & 6) && p->sym->field_18;
}

// @ 0x101a4350 open 89% regalloc: original keeps the zero in esi and reloads sym->field_18, ours rematerializes; dst/src checks are cold in the original (profile)
Tuple *MscCxxGetSDMUSrc(Tuple *t, Tuple *where)
{
    // `first` is where the tuple goes at first, and the first replicated tuple after.
    Tuple *first = where, *last;
    if (t->kind == 6) {
        if (HasDefinition(t->src) && (!t->dst || HasDefinition(t->dst))) {
            Tuple *tmp = Tuple::MakeTmpVar(t->type);
            Tuple::MakeUnary(0x510, t->type, tmp, t, Tuple::InsertBefore, first);
            return tmp;
        }
    }
    if (HasDefinition(t)) {
        Tuple *src = t->sym->field_18;
        Tuple *copy = SduReplicateDeftree(src->dst, src, &first, &last);
        if (HasDefinition(copy) && copy->sym->byte_8 == 3) {
            Tuple::FreeList(first);
            return 0;
        }
        if (first == last && first->opcode == 0x510)
            Tuple::InsertListAfter(src, first, 0);
        return copy;
    }
    return t;
}
