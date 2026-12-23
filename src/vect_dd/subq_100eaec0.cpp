// Extracting one loop bound of a dependence-test loop.
#include "tuple.h"

struct tagSYM;

struct IVInfo {
    IVInfo *next;              // 0x0
    Tuple *field_4;            // 0x4
    Tuple *field_8;            // 0x8
    int field_c;               // 0xc
    int field_10;              // 0x10
};

struct LoopLur {
    char field_0[0x39];
    unsigned char field_39;    // 0x39
    char field_3a[0xa8 - 0x3a];
    IVInfo *field_a8;          // 0xa8
    IVInfo *field_ac;          // 0xac
};

struct tagLUR {
    char field_0[0x3c];
    LoopLur *field_3c;         // 0x3c
};

class DataDependence {
    static int __fastcall DD_ExtractLoopBound(Tuple *loop, bool upper, int index, int level);
};

int __fastcall DD_DeriveDoLoopLevelFromIv(Tuple *iv);
__int64 __fastcall FixIval(__int64 value, TupleType type);

// @ 0x100eaec0 open 89% regalloc: upper is kept in dl here but in bl in the original, and the level/FixIval blocks are placed differently (the original keeps them out of line)
int __fastcall DataDependence::DD_ExtractLoopBound(Tuple *loop, bool upper, int index, int level)
{
    LoopLur *lur = ((tagLUR *)loop->field_3c)->field_3c;
    IVInfo *iv = upper ? lur->field_ac : lur->field_a8;
    int hi;

    if (level == 0) {
        if (!iv->field_8)
            return (int)0x80000000;
        if (iv->field_c) {
            if (DD_DeriveDoLoopLevelFromIv(iv->field_4) == level) {
                if (iv->field_10) {
                    __int64 v = FixIval(*(__int64 *)((char *)iv->field_10 + 0x28),
                                        *(TupleType *)((char *)iv->field_10 + 0x10));
                    hi = (int)(v >> 32);
                    return (int)v;
                }
                return 1;
            }
        } else {
            __int64 v = FixIval(*(__int64 *)((char *)iv->field_8 + 0x28),
                                *(TupleType *)((char *)iv->field_8 + 0x10));
            hi = (int)(v >> 32);
            (void)hi;
            return (int)v;
        }
    }

    for (;;) {
        if (iv->field_4)
            break;
        iv = iv->next;
        if (!iv)
            return 0;
    }

    if (lur->field_39 == 5) {
        // ...
    } else if (lur->field_39 == 3) {
        __int64 v = FixIval(*(__int64 *)((char *)iv->field_8 + 0x28),
                            *(TupleType *)((char *)iv->field_8 + 0x10));
        return (int)v - 1;
    }

    if (iv->field_c)
        return upper ? (int)0x80000000 : (int)0x7fffffff;
    return (int)0x80000000;
}
