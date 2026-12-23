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

// @ 0x10159d70 open 91% schedule: the original computes the two condition flags with sete and pushes them in the opposite order, and moves the candidate search into a cold block.
bool __fastcall LoptCombineInductionVariablesConstantDiff(tagLOOP *loop, tagFUNC *func,
    IVCombineData &a, IVCombineData &b, bool flag)
{
    unsigned char fa = (unsigned char)(Read_flag25(a.tuple) == 0x10);
    unsigned char fb = (unsigned char)(Read_flag25(b.tuple) == 0x10);
    Tuple *diff = LoptDiffToConst(b.tuple->field_30, a.tuple->field_30, fb, fa);
    if (!diff || b.isLiveOut || b.field_10)
        return false;
    if (LoptCombineInterf(b.tuple->field_34, a.field_8, b.field_8))
        return false;
    LoptReplaceInductionVariable(loop, (Tuple *)b.tuple, (Tuple *)a.tuple,
                                 diff, &a.useCount);
    b.field_18 = 1;
    if (!flag) {
        LoptAddScratch((Tuple *)a.tuple);
        Tuple *cand = LoptGetCandidate();
        if (!cand)
            return false;
    }
    return true;
}
