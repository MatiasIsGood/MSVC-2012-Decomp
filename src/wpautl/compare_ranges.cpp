// build: ltcg /Ob1
#include "accessors.h"

CHECKED_READ(high)

struct s_realt {
    double value;
    short field_8, precision;
};
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
};
#pragma pack(push, 4)
class Tuple {
public:
    char field_0[0x24];
    union {
        s_realt real;
        struct {
            int field_24;
            __int64 integer;
        };
    };
};
#pragma pack(pop)

// As in constant_equality.cpp, keep the comparison visible to the link.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    return (mask & relation) != 0;
}

// @ 0x1012dd90 open 86% inline: LTCG specializes the equality mask instead of passing one in ecx, even with frame padding.
unsigned char WpaEqualCondition(tagWPARANGEDESC *range, Tuple *low, Tuple *high, unsigned char flags)
{
    if (range->low.kind == 1)
        return range->low.integer == low->integer && range->high.integer == high->integer && range->flags == flags;
    if (range->low.kind == 2) {
        if (!_FMcompare(1, range->low.real, &low->real) || !_FMcompare(1, range->high.real, &high->real))
            return 0;
        return range->flags == flags;
    }
    return 0;
}

// @ 0x1019cf70 open 88% inline: the specialized comparison drops the mask argument and ends the flag check with sete.
unsigned char WpaEqualConditionConst(tagWPARANGEDESC *range, tagWPACONSTINFO low, tagWPACONSTINFO high, unsigned char flags)
{
    if (range->low.kind == 1)
        return range->low.integer == low.integer && Read_high(range).integer == high.integer && range->flags == flags;
    if (range->low.kind == 2) {
        if (!_FMcompare(1, range->low.real, low.real) || !_FMcompare(1, Read_high(range).real, high.real))
            return 0;
        return range->flags == flags;
    }
    return 0;
}
