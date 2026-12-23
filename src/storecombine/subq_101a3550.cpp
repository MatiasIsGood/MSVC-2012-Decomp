// PpSsaCanCreatePackedRegLeafChainTable (storecombine.obj): can the chain table's leaves be
// packed as register operands? Walks the store chain and checks every leaf's uses against the
// table's total size.
#include "tuple.h"

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    void *list;                     // 0x08
};
struct Chaintbl {
    int chains;                     // 0x00
    int length;                     // 0x04
    Tuple *entries[4][10];          // 0x08
    int type;                       // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int field_b4;                   // 0xb4
    Tuple *stores[11];              // 0xb8
    Tuple *last;                    // 0xe4
    char field_e8[0x134 - 0xe8];
    Tuple *result;                  // 0x134
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

int __fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// @ 0x101a3550 open 78% regalloc: body reconstructed from the listing (chain-table search for the store chain, symref/memref leaf checks, use-count times element size against the table total, ItfPartialInterf); the original jumps straight out of the search to the hit path (jump) so our flag-based loops and registers differ
int __fastcall PpSsaCanCreatePackedRegLeafChainTable(Chaintbl &table)
{
    Tuple *leaf = table.entries[0][0]->src;
    Tuple *end = table.last->next;
    Tuple *t = table.stores[table.length];
    int row;
    int col;

    if (table.chains <= 0)
        return 0;
    for (;;) {
        int found = 0;

        if (t == end) {
            table.result = leaf;
            return 1;
        }
        for (row = 0; row < table.chains && !found; row++) {
            for (col = 0; col < table.length; col++) {
                if (table.entries[row][col] == t) {
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            Tuple *u = t->src->next;
            if (u != 0) {
                unsigned char k = u->kind;
                if ((1u << k) & 0x66) {
                    if (k != 1 || u->reg == 0 || u->reg->kind != 1
                        || (RegAttrib[u->reg->number] & 4) == 0) {
                        if (u->prev != 0) {
                            unsigned def = u->prev->field_14 >> 2;
                            unsigned uses = ((SsaDefUses *)tls_114cc)[def].count;
                            if ((int)(uses * table.elemSize) >= table.total) {
                                if (ItfPartialInterf(leaf, u) != 0)
                                    return 0;
                            }
                        }
                    }
                }
            }
        } else {
            ItfUseOrDefInRange(t, t, leaf);
        }
        t = t->next;
    }
}
