// build: ltcg
struct tagSYM;
struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);

struct tagSYM {
    unsigned bits;
    int pad[0x8 / 4];
    tagSYM *base;                                // 0xc
    int pad_10[4];
    int field_20;
    int pad2[7];
    int field_40;
    int pad_44[2];
    unsigned char access, read, written;         // 0x4c..0x4e
};

struct PointsToAnalysis {
private:
    int __thiscall TrackMultiDep(tagSYM *, tagSYM *);
    int __thiscall TrackDep(tagSYM *, tagSYM *);
};

// TrackMultiDep (0x10237230, p2dpc/multidep.cpp) never reads `this`: with its body here the link does not load ecx
// for the call.
__declspec(noinline) int __thiscall PointsToAnalysis::TrackMultiDep(tagSYM *a, tagSYM *b)
{
    int changed = 0;
    if (!SbvTestBit((tagBV *)a->field_40, b->field_20)) {
        SbvSetBit((tagBV *)a->field_40, b->field_20);
        changed = 1;
    }
    if (!b->base->read) {
        b->base->read = 1;
        changed = 1;
    }
    if (!a->base->written) {
        a->base->written = 1;
        changed = 1;
    }
    return changed;
}

// @ 0x102371c0 open 98% layout: shrinkwrap off and 0,1,2,3,4,7,8,9,5,6 recover the ebx save and block order; the original also tests edx on the nonaggregate path before loading the bit index.
int __thiscall PointsToAnalysis::TrackDep(tagSYM *a, tagSYM *b)
{
    int result = 0;
    int flag = 0;
    unsigned base = (a->bits >> 12) & 0x1f;
    if (base == 6 || base == 7)
        flag = 1;
    base = (b->bits >> 12) & 0x1f;
    if ((base == 6 || base == 7) && flag) {
        result = TrackMultiDep(a, b);
    } else {
        unsigned long bit = b->field_20;
        if (!SbvTestBit((tagBV *)a->field_40, bit)) {
            SbvSetBit((tagBV *)a->field_40, bit);
            result = 1;
        }
    }
    return result;
}
