// Replace an immediate operand of a tuple with a physical register.
#include "tuple.h"

int __fastcall MdmCanReplaceImmedWithReg(Tuple *a, Tuple *b, tagSYM *sym);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int regno, int zero);

struct Sym24 {
    char gap[0x24];
    int regno;                                      // +0x24
};

// @ 0x10141630 forced 0,1,6,2,3,5,4; conv ?MdmCanReplaceImmedWithReg@@YIHPAVTuple@@0PAUtagSYM@@@Z dead=2
int __fastcall MdmReplaceImmedWithReg(Tuple *t1, Tuple *t2, tagSYM *sym)
{
    if (!MdmCanReplaceImmedWithReg(t1, t2, sym))
        return 0;

    int low = (unsigned short)t2->type.bits & 0xfff;
    int shift = ((Sym24 *)sym)->regno >> 3;
    if (low > shift)
        return 0;
    if (low != shift)
        sym = RegGetSubReg(sym, low << 3, 0);
    Tuple *reg = Tuple::MakeReg(0x4fb, t2->type, sym, sym);
    Tuple::ReplaceSrc(t1, t2, reg);
    return 1;
}
