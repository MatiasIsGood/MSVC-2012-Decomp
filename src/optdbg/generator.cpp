// CDbgInfoGenerator static helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dacb0 open inline: the original calls the list allocator's constructor out of line with the list itself as the allocator, this build inlines it
CDbgInfoGenerator::CDbgInfoGenerator(tagFUNC *func, DebugInfoClasses::DebugSOptimizedCodeSymbols *syms)
    : syms(syms), field_8(0), field_c(0), field_10(0), func(func),
      field_18(0), field_1c(0), field_20(0),
      frames(),
      field_2c(0), field_30(0), field_34(0)
{
}

void CDbgInfoGenerator::CollectBinaryAnnotation()
{
}

// @ 0x101dbeb0 forced conv ?ExposeImplicitDefinition@CDbgInfoGenerator@OptDbg@@IAEXPAVTuple@@@Z dead=0
void CDbgInfoGenerator::ExposeImplicitDefinition()
{
    struct Inner { char field_0[4]; void *field_4; };
    struct Outer { char field_0[0x20]; Tuple *field_20; };
    Inner *inner = (Inner *)func->field_8;
    Outer *outer = (Outer *)inner->field_4;
    Tuple *t = outer->field_20;
    while (t) {
        if (t->flags & 1)
            ExposeImplicitDefinition(t);
        t = t->prev;
    }
}

// @ 0x101dccc0 open regalloc: the compiler uses esi instead of a stack frame, and test al instead of and eax
tagSYM *CDbgInfoGenerator::GetNormalizedSym(Tuple *t)
{
    tagSYM *result = 0;
    unsigned x = 1;
    x <<= t->kind;
    x &= 0x1e;
    if (x)
        result = GetNormalizedSym((Tuple *)t->field_24);
    return result;
}

// (also written as 0x101dcb20 in src/optdbg/basereg.cpp, open there; that one counts) schedule: only the jump displacement differs (jne to +0x1c vs +0xc)
tagSYM *CDbgInfoGenerator::GetBaseRegister(tagFUNC *func, tagSYM *sym)
{
    tagFUNC *f = (tagFUNC *)sym->field_4;
    if (f->field_34 != 1)
        return (tagSYM *)func->field_78;
    if ((f->field_3f & 0xe) == 6 || (f->field_42 & 0x80))
        return (tagSYM *)func->field_78;
    return (tagSYM *)func->field_74;
}

} // namespace OptDbg
