// UseArray and UseDwordType of the DPC code emitter.
#include "tuple.h"

struct tagSYM {
    unsigned int field_0;
    char pad[8];
    void *field_c;
};

class DPCCodeEmitter {
protected:
    static int __fastcall UseArray(tagSYM *sym);
    static int __fastcall UseDwordType(Tuple *t);
    static int __fastcall UseDwordType(TupleType type);
};

// Also written as 0x10237920 in src/p2dpc/tupletype.cpp, exact there; that one counts.
int __fastcall DPCCodeEmitter::UseDwordType(Tuple *t)
{
    return UseDwordType(*(TupleType *)((char *)t + 0x10));
}

// @ 0x102372d0 forced prio _sym$1 first
int __fastcall DPCCodeEmitter::UseArray(tagSYM *sym)
{
    int result = 0;
    Tuple *t = (Tuple *)sym->field_c;
    if (t->type.bits != 0)
        result = 1;
    else if (!UseDwordType(*(TupleType *)&sym->field_0))
        result = 1;
    return result;
}
