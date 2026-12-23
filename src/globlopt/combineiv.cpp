// Combining two induction variables whose difference is a constant.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(flag25)

struct tagLOOP;
struct tagFUNC;
struct tagSYM;
Tuple *__fastcall LoptDiffToConst(Tuple *a, Tuple *b, unsigned char c1, unsigned char c2);
unsigned char __fastcall LoptCombineInterf(Tuple *a, Tuple *b, Tuple *c);
void __fastcall LoptReplaceInductionVariable(tagLOOP *loop, Tuple *a, Tuple *b, Tuple *diff, int *count);
void __fastcall LoptAddScratch(Tuple *t);
Tuple *__fastcall LoptGetCandidate();

struct IVTuple {
    char pad[0x25];
    unsigned char flag25;
    char pad2[0xa];
    Tuple *field_30;
    Tuple *field_34;
};
struct IVCombineData {
    IVTuple *tuple;
    tagSYM *sym;
    Tuple *field_8;
    void *block;
    unsigned char field_10;
    unsigned char isLiveOut;
    int useCount;
    unsigned char field_18;
};

// @ 0x10159d70 open 93% regalloc: with frame align pad only the two flags differ: the original keeps them in dl and al and pushes the whole registers, this build spills one and widens the other; the scratch loop is also in another place
bool __fastcall LoptCombineInductionVariablesConstantDiff(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag)
{
    IVTuple *at = a.tuple;
    bool fa = at->flag25 == 0x10;
    bool fb = Read_flag25(b.tuple) == 0x10;
    Tuple *diff = LoptDiffToConst(b.tuple->field_30, at->field_30, fb, fa);
    if (!diff || b.isLiveOut || b.field_10)
        return false;
    IVTuple *replaced = b.tuple;
    if (LoptCombineInterf(replaced->field_34, a.field_8, b.field_8))
        return false;
    LoptReplaceInductionVariable(loop, (Tuple *)replaced, (Tuple *)a.tuple,
                                 diff, &a.useCount);
    b.field_18 = 1;
    if (!flag) {
        Tuple *candidate = (Tuple *)a.tuple;
        do
            LoptAddScratch(candidate);
        while ((candidate = LoptGetCandidate()) != 0);
    }
    return true;
}
