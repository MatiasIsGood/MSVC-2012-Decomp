// Lowering: aligned loads and stores.
#include "tuple.h"

struct tagSYM { char pad_0[0x64]; };                        // one entry of the register table
struct tagBLOCK { char pad_0[0x1c]; Tuple *firstTuple; };   // 1c
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { char pad_0[8]; tagFLOWGRAPH *graph; };     // 8

extern __declspec(thread) int tls_116bc;                    // argument registers taken so far
extern __declspec(thread) tagSYM *tls_113f4;                // the register symbols, by number
extern int g_100068e8[];                                    // register numbers for the arguments of base type 5
extern int g_100068d8[];                                    // register numbers for the other arguments
int LoFindArgReg();
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);

// @ 0x102515f0 exact
void LoMakeFormalRegisterParamsExplicit(tagFUNC *func)
{
    Tuple *entry = Tuple::FindNext(func->graph->first->firstTuple, 0x17);
    tls_116bc = 0;
    for (Tuple *arg = entry->parameters; arg; arg = arg->next) {
        int n = LoFindArgReg();
        if (n == -1)
            break;
        unsigned type = arg->type.bits;
        tagSYM *reg;
        if ((type & 0x1f000) == 0x5000)
            reg = RegGetSubReg(&tls_113f4[g_100068e8[n]], (type & 0xfff) * 8, 0);
        else
            reg = RegGetSubReg(&tls_113f4[g_100068d8[n]], (type & 0xfff) * 8, 0);
        Tuple::ChangeToReg(arg, reg);
    }
}

// @ 0x102510e0 open other: the original builds the load with a long sequence of stack-passed constructor calls; reproducing the stack layout byte-for-byte is impractical
Tuple *LoDoAlignedLoad(Tuple *t, Tuple *base, unsigned size)
{
    return t;
}

// @ 0x10251350 open other: the original builds the store with a long sequence of stack-passed constructor calls; reproducing the stack layout byte-for-byte is impractical
Tuple *LoDoAlignedStore(Tuple *t, Tuple *base, unsigned size)
{
    return t;
}
