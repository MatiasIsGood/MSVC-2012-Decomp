// Gen/kill of uninitialised-variable warnings.
// TupleType has a user-declared copy constructor (tuple.h), so a TupleType passed by
// value is built in a stack temporary; the fleet copy of the class has no constructor
// and only pushes the raw bits (docs/codegen.md, CreateRestrictUserVarDef).
#include "tuple.h"

struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    tagSYM *classType;                              // +0xc: the class type for a class symbol
    char pad_10[0x10];
    int field_20;                                   // +0x20
    char pad_24[0x14];
    int field_38;                                   // +0x38: index into the symbol table
};
struct tagBV;
void SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall WrnIsEmptyClass(tagSYM *sym, TupleType type);
extern __declspec(thread) tagSYM **tls_11558;

// @ 0x101ecb80 open 91% frame: the compiler sinks push esi/edi and puts the TupleType argument in a dead arg slot
void __fastcall WrnUninitGenKillSrcSym(Tuple *a, Tuple *b, tagBV *bv1, tagBV *bv2, int flag)
{
    if (flag != 0)
        return;
    if (WrnIsEmptyClass(b->sym, b->type))
        return;
    tagSYM *sym = b->sym;
    unsigned long idx = sym->field_38;
    if (idx != 0) {
        tls_11558[idx] = sym;
        sym = sym->classType;
        tls_11558[sym->field_38] = sym;
        SbvSetBit(bv2, idx);
        *(unsigned char *)&a->field_24 |= 1;
    }
}
