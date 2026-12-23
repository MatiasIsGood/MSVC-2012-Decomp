// @ 0x100eaec0 open 34% partial: the entry picks the upper/lower IV list (VectInfo +0xac / +0xa8), walks
// it and takes a bound with FixIval; the level/kind cases and the exact list fields are not
// reconstructed (no reference source: the function is 2012-only).
#include "tuple.h"

struct VectInfo {
    char field_0[0xa8];
    void *field_a8;     // lower-bound list
    void *field_ac;     // upper-bound list
};
struct LoopRef {
    LoopRef *next;      // +0
    void *field_4;      // +4
    Tuple *iv;          // +8
    int field_c;        // +0xc
    int field_10;       // +0x10
};
long long FixIval(TupleType, int, int);
int DD_DeriveDoLoopLevelFromIv(Tuple *);

class DataDependence {
    static int DD_ExtractLoopBound(Tuple *, bool, int, int);
};

int DataDependence::DD_ExtractLoopBound(Tuple *loop, bool upper, int level, int index)
{
    VectInfo *info = (VectInfo *)loop->field_3c;
    LoopRef *ref = (LoopRef *)(upper ? info->field_ac : info->field_a8);
    if (index != 0)
        return 0;
    for (; ref != 0; ref = ref->next) {
        if (ref->field_4 != 0) {
            long long bound = FixIval(ref->iv->type, ref->iv->field_28, ref->iv->field_2c);
            return (int)(bound >> 32);
        }
    }
    return 0;
}
