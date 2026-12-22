// build: ltcg /Ob1
#include "accessors.h"

CHECKED_READ(kind)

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
        unsigned key;
    };
};

// Keep the comparison visible for the register arguments of the linked helper.
extern "C" int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    return (mask & relation) != 0;
}

// @ 0x10079780 open 94% frame: omits the spare word and LTCG specializes the comparison mask instead of passing one in ecx
int WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b)
{
    if (Read_kind(a) != Read_kind(b))
        return 0;
    if (Read_kind(a) == 1)
        return a->integer == b->integer;
    if (Read_kind(a) == 2)
        return _FMcompare(1, a->real, b->real);
    return a->key == b->key;
}
