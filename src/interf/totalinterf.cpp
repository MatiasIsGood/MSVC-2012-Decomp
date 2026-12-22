// Whether two tuples interfere over their whole range.
#include "internal.h"
#include "accessors.h"

CHECKED_READ(field_24)

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ec2c;      // lowest indirect descriptor

struct IndirInfo {
    char pad_0[8];
    unsigned char kind_8;
    char pad_9[3];
    int field_c;
    char pad_10[0x14];
    int field_24;
    int field_28;
};

int __fastcall ItfSymsTotalInterf(tagSYM *, tagSYM *);
int __fastcall IndirCompleteOverlap(Tuple *, Tuple *);

// @ 0x100e49e0 open 89% regalloc: the original's interval check ends with cmp/jl to the shared return-0 block and a separate xor/inc/jmp for true; this build merges the final result with setge, and spills where differently
int __fastcall ItfTotalInterf(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    switch (a->kind) {
    case 1: {
        IndirInfo *pa = (IndirInfo *)a->field_28;
        if (pa->kind_8 != 2) {
            if (b->kind != 1)
                return 0;
            IndirInfo *pb = (IndirInfo *)b->field_28;
            if (!pb)
                return 0;
            if (pa->field_c != pb->field_c)
                return 0;
            int v = pb->field_28;
            if (pa->field_28 > v)
                return 0;
            if (Read_field_24(pa) + pa->field_28 >= Read_field_24(pb) + v)
                return 1;
            return 0;
        }
        break;
    }
    case 2:
        break;
    case 6: {
        if (b->kind != 6) return 0;
        IndirInfo *pa = (IndirInfo *)a->field_28;
        if ((unsigned)pa != (unsigned)b->field_28)
            return 0;
        if ((unsigned)pa < (unsigned)tls_ec2c)
            return 0;
        return IndirCompleteOverlap(a, b);
    }
    default:
        return 0;
    }
    if (b->kind != 2) {
        if (b->kind != 1)
            return 0;
        IndirInfo *pb = (IndirInfo *)b->field_28;
        if (pb && pb->kind_8 != 2)
            return 0;
    }
    return ItfSymsTotalInterf(a->sym, b->sym);
}
