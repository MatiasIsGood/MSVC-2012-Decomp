// Restricting a compare operand to the 32-bit signed-integer form.
#include "tuple.h"
#include "sym.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const TupleType g_103e7fc0, g_103e7fcc, g_103e7fd0;
extern "C" int g_103e7fc4;

// The symbol bytes the unroller's simple-variable test reads.
struct SymLeafFlags {
    char pad[8];
    unsigned char kind;     // +8
    unsigned char fl5;      // +9
    unsigned char fl6;      // +a
};

static __forceinline bool LurTypeIsSi32(TupleType ty)
{
    return TupleType::EquivType(ty, g_103e7fc0) || TupleType::EquivType(ty, g_103e7fcc) ||
           TupleType::EquivType(ty, *(TupleType *)&g_103e7fc4) || TupleType::EquivType(ty, g_103e7fd0);
}

// A leaf the unroller can treat as a plain variable: a SYM leaf that is a
// temporary/auto/parameter, or a register leaf that is not a float register
// before code generation (lur.c: LurDeriveFinalSimpleLeaf).
static __forceinline int LurSimpleVarLeaf(Tuple *d)
{
    unsigned char k = d->kind;

    if (NoCodeGenPass.value) {
        if (k != 1) {                                   // not TK_REG
            if (k != 2)                                 // not TK_SYM
                return 0;
            if (!(((unsigned char *)d->sym)[0x44] & 4))
                return 0;
        }
    } else {
        if (k != 1 || (d->reg->kind == 4 && (d->type.bits & 0xf000) == 0x5000)) {
            tagSYM *sym;
            SymLeafFlags *sf;
            if (k != 2)
                return 0;
            sym = d->sym;
            if (*(void **)((char *)sym->field_c + 0x10) != 0)
                return 0;
            sf = (SymLeafFlags *)sym;
            if (sf->kind != 4 && sf->kind != 5 && sf->kind != 3 && sf->kind != 6)
                return 0;
            if ((sf->fl5 & 2) && (sf->fl6 & 0x80))
                return 0;
        }
    }
    return 1;
}

// @ 0x100cd530 open 73% other: ported from the 2005 algorithm; the inlined simple-variable leaf test and the four EquivType type checks differ from the original's branch order and details
int __fastcall LurTmpRestrictToSi32(Tuple *cmp)
{
    Tuple *a = cmp->src;
    Tuple *b = a->next;

    if ((LurSimpleVarLeaf(a) && a->prev) || (LurSimpleVarLeaf(b) && b->prev)) {
        if (LurSimpleVarLeaf(a) && a->prev && LurTypeIsSi32(b->type))
            return 1;
        if (LurSimpleVarLeaf(b) && b->prev && LurTypeIsSi32(a->type))
            return 1;
    }
    return 0;
}
