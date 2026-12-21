// Constructing a new outline function from a range of tuples.
#include "fleet/tuple_s062.h"

struct tagFUNC {
    char pad_0[0x10];
    tagSYMBOL *field_10;
    Tuple *field_14;
    int field_18;
};

struct tagSYMBOL;
struct tagBLKNEST;

char *__fastcall getmem(unsigned pool, unsigned size);

tagFUNC *__fastcall OtlMakeOutlineFunction(tagFUNC *a, tagSYMBOL *b, tagBLKNEST *nest,
                                           Tuple *t, int i1, int i2);

// @ 0x101def50 forced conv ?OtlMakeOutlineFunction@@YIPAUtagFUNC@@PAU1@PAUtagSYMBOL@@PAUtagBLKNEST@@PAVTuple@@HH@Z dead=4
tagFUNC *__fastcall OtlMakeOutlineFunctionFromTuples(tagFUNC *a, tagSYMBOL *b, Tuple *t1,
                                                     Tuple *t2, Tuple *t3, int i1, int i2)
{
    unsigned pool = 8;
    tagFUNC *f = (tagFUNC *)getmem(pool, 0x28);
    f->field_18 = 0;
    f->field_10 = (tagSYMBOL *)t1;
    f->field_14 = t2;
    return OtlMakeOutlineFunction(a, b, (tagBLKNEST *)f, t3, pool, 1);
}
