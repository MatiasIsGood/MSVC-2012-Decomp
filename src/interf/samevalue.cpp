// Comparing the value sets recorded for two block ranges.
#include "internal.h"

unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);

struct tagBLOCK {
    char pad_0[0x48];
    tagBV *field_48;
    tagBV *field_4c;
    char pad_50[0x68];
    int field_b8;
};
struct tagPASRDLIST {
    char pad_0[8];
    tagBV *field_8;
    tagBLOCK *field_c;
};

// @ 0x100d3790 forced 0,1,2,8,10,3,4,5,7,9,6; frame align pad
int __fastcall ItfSameValue(tagPASRDLIST *rec, tagBLOCK *block, tagBV *bv, int flag)
{
    tagBLOCK *blk = rec->field_c;
    if (blk && SbvCmp(bv, rec->field_8)) {
        if (blk == block || !flag)
            return 1;
        tagBV *x = SbvCreateFrom(bv);
        tagBV *y = SbvCreateFrom(bv);
        int same;
        if (blk->field_b8 < block->field_b8) {
            SbvAnd(x, blk->field_4c);
            SbvAnd(y, block->field_48);
        } else {
            SbvAnd(x, blk->field_48);
            SbvAnd(y, block->field_4c);
        }
        same = SbvCmp(x, y);
        SbvFree(x);
        SbvFree(y);
        return same;
    }
    return 0;
}
