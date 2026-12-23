// @ 0x101a3550 open
// PpSsaCanCreatePackedRegLeafChainTable from storecombine.obj: decides whether
// the packed register leaf chain table of a Chaintbl can be created, by walking
// the chain rows for the entry tuple and checking its SSA definition and uses.
#include "tuple.h"

struct Chaintbl {
    int rows;                       // 0
    int index;                      // 4
    Tuple *chain[4][10];            // 8
    unsigned field_a8;              // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int field_b4;                   // 0xb4
    Tuple *entries[11];             // 0xb8
    Tuple *field_e4;                // 0xe4
    char field_e8[0x4c];
    Tuple *field_134;               // 0x134
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 8
    char field_9[3];
    tagSYM *base;                   // 0xc
    char field_10[0x10];
    unsigned number;                // 0x20
};

struct SsaUse {
    Tuple **slot;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

int ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
int ItfPartialInterf(Tuple *, Tuple *);

static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

int __fastcall PpSsaCanCreatePackedRegLeafChainTable(Chaintbl &tbl)
{
    Tuple *entry = tbl.entries[tbl.index];
    Tuple *last = tbl.field_e4;
    int row = 0;
    Tuple **rowPtr = &tbl.chain[0][0];

    if (tbl.rows <= 0)
        return 0;

    Tuple *end = last->next;
    for (;;) {
        Tuple *src = (*rowPtr)->src;
        if (entry == end) {
            tbl.field_134 = src;
            return 1;
        }
        // Look for the entry tuple in the chain rows.
        {
            int r = 0;
            Tuple **p = rowPtr;
            bool found = false;
            for (; r < tbl.rows; r++) {
                for (int c = 0; c < tbl.index; c++) {
                    if (p[c] == entry) {
                        found = true;
                        break;
                    }
                }
                if (found)
                    break;
                p += 10;
            }
            bool nextRow = false;
            if (found) {
                Tuple *t = entry->src;
                Tuple *def = t->next;
                if (def && In(def->kind, 0x66) && def->kind == 1) {
                    tagSYM *reg = def->reg;
                    if (reg && reg->kind == 1 && !(RegAttrib[reg->number] & 4)) {
                        Tuple *ud = def->prev;
                        if (ud) {
                            unsigned idx = ud->field_14 >> 2;
                            if ((int)(tls_114cc[idx].count * tbl.elemSize) >= tbl.total
                                && ItfPartialInterf(def, src))
                                nextRow = true;
                        }
                    }
                }
            } else {
                ItfUseOrDefInRange(entry, entry, src);
            }
            if (nextRow) {
                if (++row >= tbl.rows)
                    break;
                rowPtr += 10;
                continue;
            }
        }
        entry = entry->next;
        end = last->next;
    }
    return 0;
}
