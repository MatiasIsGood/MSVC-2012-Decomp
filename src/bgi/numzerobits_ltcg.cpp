// build: ltcg
// NumZeroBits and NextMaskFits (bgi.obj). The whole-program link knows that SSGetBESym leaves ecx (its argument) alone, so `a` is
// read from ecx after the call. The body below stands in for SSGetBESym (0x1005fc70, still open in
// p2symtab-accessors/attributes.cpp: a lookup in the thread's front-end symbol map); like the original it only
// uses eax and edx and leaves its argument in ecx.
#include "fleet/bgi_s028.h"

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) BeSymMap tls_858;

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymEntry *entry = tls_858.buckets[sym->field_28 & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// @ 0x101c8a60 exact
unsigned NumZeroBits(tagSYMBOL *a, tagSYMBOL *b)
{
    tagSYM *sym = SSGetBESym(a);
    unsigned c = (a->field_18 + 7 + sym->field_24) & ~7u;
    return (b->field_18 - c) >> 3;
}

// Whole bytes that hold `value` units. Its callers all pass 8, so the link turns the division into a shift and stops
// passing the divisor.
__declspec(noinline) unsigned CeilDiv(unsigned value, unsigned divisor)
{
    unsigned quotient = value / divisor;
    if (value % divisor)
        ++quotient;
    return quotient;
}

// Whether `next` still fits into the 64-bit mask that starts `offset` bits before the end of `sym`. The __assume keeps the
// start a value of its own; without it the three terms are added in another order.
// @ 0x101c8a20 forced reg t130 esi
int NextMaskFits(tagFUNC *, tagSYMBOL *sym, tagSYMBOL *next, unsigned offset)
{
    unsigned bits = CeilDiv(SSGetBESym(next)->field_24, 8);
    unsigned start = NumZeroBits(sym, next) + offset;
    __assume(start >= offset);
    bits += start;
    return bits <= 0x39;
}
