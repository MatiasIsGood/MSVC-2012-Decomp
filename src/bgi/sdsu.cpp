// SDSU source checks.
#include "fleet/bgi_s029.h"

// What a tuple's field_24 points to; its field at 0x18 is passed to IsBetween.
struct DefinitionHolder { char pad_0[0x18]; Tuple *field_18; };

// @ 0x101c6d80 exact
int __fastcall HasBrokenSDSUSrc(Tuple *t, Tuple *end)
{
    for (Tuple *src = t->src; src; ) {
        Tuple *next = src->next;
        if ((1 << src->kind) & 6) {
            Tuple *definition = ((DefinitionHolder *)src->field_24)->field_18;
            if (definition && !IsBetween(definition, t, end))
                return 1;
        }
        src = next;
    }
    return 0;
}
