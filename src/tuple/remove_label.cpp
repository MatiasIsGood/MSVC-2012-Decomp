// build: ltcg /Ob1
#include "tuple.h"
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x2d];
    unsigned char field_35;
    char field_36[0x11];
    unsigned char flags47;
};
enum tagMEMPOOL { SymbolPool = 0 };
char *namestring2(tagSYMBOL *, unsigned char);
char *pstrdup(const char *, tagMEMPOOL);

// Keep the pragma live in edx across the search.
Tuple *Tuple::FindNextInstr(Tuple *t)
{
    do {
        t = t->next;
    } while (t && !(t->flags & TUPLE_IS_INSTR));
    return t;
}

// The unused argument drops when the unlink operation is visible to LTCG.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x100b2bc0 open 84% layout: padding and label in esi recover the hot path, but the name allocation stays contiguous with LTCG
void Tuple::RemoveLabel(Tuple *label)
{
    tagSYMBOL *symbol = (tagSYMBOL *)label->indirectSym;
    unsigned char kind = symbol->field_35;
    if (!kind || kind == 0x5a) {
        if (kind == 0x5a && !symbol->name)
            symbol->name = pstrdup(namestring2(symbol, 0), SymbolPool);
        Tuple *pragma = MakePragma(0x59e);
        pragma->field_28 = (int)symbol;
        Tuple *where = FindNextInstr(label);
        InsertBefore(where ? where : label, pragma);
    }
    if (symbol->flags47 & 1)
        RemoveNBRefLabel(label);
    for (Tuple *ref = label->dst; ref; ref = ref->next)
        RemoveNBRefLabel(ref);
    Remove(label, 0);
}
