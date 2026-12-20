// Inserting security side effects and wrapping calls.
#include "tuple.h"

unsigned __fastcall SSSetPASIndex(tagSYMBOL *sym, unsigned index);

// @ 0x101c7840 exact
void __fastcall InsertSecuritySideEffect(tagFUNC *fn, Tuple *t)
{
    Tuple *addr = t->dst;
    TupleType argType = addr->type;
    Tuple *e = Tuple::MakeExcept(0x577, argType);
    *(unsigned char *)((char *)e + 0x3c) |= 2;
    Tuple::AppendSrc(e, (Tuple *)*(unsigned *)((char *)t + 0x34));
    Tuple::InsertAfter(t, e);
    Tuple *src = (Tuple *)*(unsigned *)((char *)t + 0x34);
    Tuple *b = (Tuple *)*(unsigned *)((char *)src + 0x24);
    SSSetPASIndex((tagSYMBOL *)*(unsigned *)((char *)b + 4), 1);
    src = (Tuple *)*(unsigned *)((char *)t + 0x34);
    src = (Tuple *)*(unsigned *)((char *)src + 0x24);
    *(unsigned char *)((char *)src + 0xa) |= 4;
}
