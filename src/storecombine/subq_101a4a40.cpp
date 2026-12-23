// @ 0x101a4a40 open 83%
// Store forwarding: for every chain in the table, check the memory leaf against the
// destination chain of the chain's tuple; returns 0 when two leaves overlap partially.
#include "tuple.h"

// The chain table of this object (see chain_table.h for the part the other functions use):
// an int pair, then a long array; this function reads it as a running Tuple* array.
struct Chaintbl {
    int field_0;
    int length;                                    // 0x04
    char field_8[0xc0 - 8];
    Tuple *entries[1];                             // 0xc0
};

int __fastcall PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int __fastcall PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

int __fastcall PpSsaStoreForwardingCheckChainTable(Chaintbl &table)
{
    Tuple **p = table.entries;
    for (int i = 1; i < table.length; ++i, ++p) {
        Tuple *mem = p[20];
        if (!mem)
            continue;
        long off1;
        PpSsaIsMemLeaf(mem, &off1);
        Tuple *x = p[0];
        for (Tuple *y = x->prev; y; y = y->prev) {
            if (!(y->flags & 1))
                continue;
            if (y->parameters != x->parameters)
                break;
            for (Tuple *s = y->dst; s; s = s->next) {
                if (!ItfPartialInterf(s, mem))
                    continue;
                if (!PpSsaAreMemsCompatible(s, mem, 0))
                    continue;
                long off2;
                PpSsaIsMemLeaf(s, &off2);
                unsigned size1 = mem->type.bits & 0xfff;
                unsigned size2 = s->type.bits & 0xfff;
                if (off2 <= off1) {
                    if (off2 + (int)size2 > off1) {
                        if (off2 + (int)size2 < off1 + (int)size1)
                            return 0;
                    }
                } else if (off1 + (int)size1 > off2) {
                    return 0;
                }
                break;
            }
        }
    }
    return 1;
}
