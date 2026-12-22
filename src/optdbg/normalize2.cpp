#include "fleet/optdbg_s039.h"

namespace OptDbg {

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md, *Loops and
// conditions*); the expression in place lets the compiler narrow the test to `test al, 0x1e`.
static __forceinline int normalizedKindMask(unsigned kind)
{
    int mask = (1 << kind) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// Not recursive: the call goes to the other overload, GetNormalizedSym(tagSYM *). Written as recursion, as the attempt
// in src/optdbg/generator.cpp has it, the compiler makes a loop or a tail jump of the call.
// @ 0x101dccc0 exact
tagSYM *__fastcall CDbgInfoGenerator::GetNormalizedSym(Tuple *t)
{
    // The mask is 0 when the tuple's kind does not count, and that is what is returned then, as in the original.
    tagSYM *result = (tagSYM *)normalizedKindMask(t->kind);
    if (result) {
        result = GetNormalizedSym((tagSYM *)t->field_24);
    }
    return result;
}

} // namespace OptDbg
