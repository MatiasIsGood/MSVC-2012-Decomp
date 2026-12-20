// Testing whether an induction variable cannot be renamed (lur.obj).
#include "lur.h"
#include "tuple.h"

struct tagSEC;

int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

namespace {

struct SecondaryIV {
    Tuple *primary;                                // 0
    char pad_4[0x10];
    SecondaryIV *next;                             // 0x14
};

struct LurState {
    char pad_0[0x48];
    Tuple *field_48;                               // 0x48
};

} // namespace

// @ 0x1008b300 forced 0,1,2,6,3,5,7,9,10,4,8
int __fastcall LurIsUnrenamableIV(Tuple *t, tagLOOP *loop)
{
    LurState *lur = (LurState *)loop->lur;
    Tuple *candidate = lur->field_48;
    if (candidate && Tuple::CmpLeafs(t, candidate) == 0)
        return 0;
    for (SecondaryIV *sec = (SecondaryIV *)loop->field_44; sec; sec = sec->next) {
        if (Tuple::CmpLeafs(t, sec->primary) == 0 &&
            !LurCanRenameSecondaryIV((tagSEC *)sec))
            return 1;
    }
    return 0;
}
