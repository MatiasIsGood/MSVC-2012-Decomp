// Computes the split-point cost table (SATs) of one btopt kind.
#include "tuple.h"

struct BlockLink { char field_0[0xb8]; int number; };
struct tagSYM { char field_0[8]; unsigned char kind; };
class btopt {
    int field_0[6];
    BlockLink *field_18;         // +0x18
    BlockLink *field_1c;         // +0x1c
    char field_20[8];
    tagSYM *sym_28;              // +0x28
    char field_2c[4];
    __int64 low_30;              // +0x30
    __int64 high_38;             // +0x38
    char field_40[0x10];
    unsigned long op_50;         // +0x50
    char field_54[0x220];
    unsigned short field_274;    // +0x274
    char field_276[0x1882];
    int field_1af8;              // +0x1af8
    int BTComputeSATs();
};
int __fastcall MaxInt(__int64, __int64);
int __fastcall MinInt(__int64, __int64);

// @ 0x10042900 open 7% partial: only the entry block (kind-count setup, sym-kind test) is decoded; the SAT computation itself is not reconstructed
int btopt::BTComputeSATs()
{
    int first = field_18->number;
    int last = field_1c->number;

    field_1af8 = 0;
    int count = last - first + 2;
    field_274 = 0;
    if (sym_28->kind == 3) {
        op_50 = 0x4fc;
        low_30 = MaxInt(low_30, high_38);
        high_38 = MinInt(low_30, high_38);
    }
    return count;
}
