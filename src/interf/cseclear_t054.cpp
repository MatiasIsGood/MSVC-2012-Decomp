// interf.obj: clear the value info recorded for a symbol in CSE tables.
#include "internal.h"

extern __declspec(thread) int tls_index;
struct SymNode { SymNode *next; tagSYM *sym; };
extern __declspec(thread) SymNode *tls_ecb8;

int ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
int ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
int ItfCSETypeIsKilled(tagSYM *sym, unsigned type);

// @ 0x100e4f90 forced 0,12,1,11,2,3,4,10,13,5,6,7,9,8~
void __fastcall ItfCSEClearSymValueInfo(tagSYM *sym, Tuple *tuple, unsigned type)
{
    for (SymNode *node = tls_ecb8; node; node = node->next) {
        tagSYM *s = node->sym;
        if (s->byte_8 == 3 || !s->field_38)
            continue;
        if (sym && !ItfSymsPartialInterf(sym, s))
            continue;
        if (tuple && !ItfIsMemberOfPas(s, (unsigned)tuple->field_28))
            continue;
        if (!type || ItfCSETypeIsKilled(s, type))
            s->field_38 = 0;
    }
}
