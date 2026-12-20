#include "type_builder.h"

struct tagRICHTYPE {
    char field_0[0x20];
    TypeSystem::Vftable *vftables;
};

namespace TypeSystem {
struct Vftable {
    char field_0[8];
    tagRICHTYPE *owner;
    char field_c[12];
    Vftable *next;
};

// @ 0x10134c60 forced 0,1,5,3,2,4
void Builder::LinkVftableAndOwner(Vftable *table, tagRICHTYPE *owner)
{
    table->owner = owner;
    Vftable *tail = owner->vftables;
    if (!tail)
        owner->vftables = table;
    else {
        for (; tail->next; tail = tail->next)
            ;
        tail->next = table;
    }
}

// @ 0x10130630 exact
void TRReader::SkipPadding()
{
    if (!IsAtEndOfFile()) {
        unsigned char leaf = *cursor;
        if (leaf >= 0xf0 && leaf <= 0xff)
            cursor += leaf - 0xf0;
    }
}
}
