// @ 0x10171be0 open 27% partial: only the kind != 6 branch is reconstructed (SymMakeEquiv + MakeSym); the kind-6 packed-memory branch (ItfNewPAS, MakeIndir, link fixups) is not
// PpSsaCreatePackedMemLeafHelper from storecombine.obj: for a tuple whose kind is not 6 it makes
// a symbol leaf over the tuple's symbol; for kind 6 it builds the packed-memory (PAS) leaf.
// The kind-6 branch is not reconstructed yet.
#include "tuple.h"

tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, long flags);

Tuple *__fastcall PpSsaCreatePackedMemLeafHelper(Tuple *t, TupleType type)
{
    if (t->kind != 6) {
        unsigned bits = type.bits & 0xfff;
        TupleType masked;
        masked.bits = bits;
        tagSYM *sym = SymMakeEquiv(t->sym, (tagSYM *)bits, masked, 0);
        return Tuple::MakeSym(t->opcode, type, sym);
    }
    return 0;                                   // kind 6: not reconstructed
}
