// @ 0x1007dc00 open 74% regalloc: no 2005 source exists for this one; the body is decoded from the listing (Chaintbl rows/cols/chain[4][10] at 8, total 0xac, elemSize 0xb0, row 0xb4, field_b8 0xb8, end 0xbc, last 0xe4; PpSsaIsIntConst on store->src; the index==0 fast path is exact; the chain-offset compares with PpSsaIsMemLeaf and the tls_114cc SsaDefUses path are approximate) and every helper call target matches; c2 uses a 0x10 frame where the original has push ecx; push ecx, and the block joins on the partly-read paths differ (several original joins are assignments, not returns)
#include <intrin.h>

// Tuple fields read here (the shared layout).
class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 4
    unsigned long opcode;           // 8
    unsigned char kind;             // c
    unsigned char flags;            // d
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    unsigned defFlags : 2;          // 0x14
    unsigned defNo : 30;
    Tuple *def;                     // 0x18
    unsigned field_1c_lo : 4;
    unsigned field_1c_hi : 28;
    unsigned short line;            // 0x20
    short field_22;
    struct tagSYM *sym;             // 0x24
    union { struct tagSYM *reg; unsigned pas; };
    struct tagSYM *indirect;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long field_38;
    unsigned char field_3c;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
// A table of store chains: rows of stores to combine, one column per element.
struct Chaintbl {
    int rows;                       // 0
    int cols;                       // 4
    Tuple *chain[4][10];             // 0x08
    TupleType type;                 // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int row;                        // 0xb4
    int field_b8;                   // 0xb8
    Tuple *end[10];                 // 0xbc
    Tuple *last;                    // 0xe4
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern "C" unsigned long _tls_index;
struct ThreadState {
    char pad_0[0x114cc];
    SsaDefUses *defUses;            // 0x114cc
};
#define TLS (*(ThreadState **)((char *)__readfsdword(0x2c) + _tls_index * 4))

int PpSsaIsIntConst(Tuple *, __int64 *);
int PpSsaIsMemLeaf(Tuple *, long *);
int PpSsaTup1Dominates2(Tuple *, Tuple *);
int PpSsaCanBroadcast(Tuple *, Chaintbl *);

int __fastcall PpSsaAddStoreToChaintbl(Chaintbl &table, Tuple *store, int index)
{
    if (index >= 4)
        return 0;
    if (PpSsaIsIntConst(store->src, 0)) {
        if (index == 0) {
            table.chain[0][0] = store;
            table.cols = 1;
            table.rows = 1;
            table.row = 0;
            table.field_b8 = 0;
            table.end[0] = store;
            table.last = store;
            return 1;
        }
        long off1, off2, off3;
        PpSsaIsMemLeaf(store->dst, &off1);
        Tuple *c1 = table.chain[table.row][0];
        PpSsaIsMemLeaf(c1->dst, &off2);
        if (off1 < off2)
            return 0;
        Tuple *c2 = table.chain[table.field_b8][0];
        PpSsaIsMemLeaf(c2->dst, &off3);
        if (off1 <= off3)
            return 0;
        table.field_b8 = index;
        int diff = off1 - off2;
        if (diff <= 0 || diff >= table.total)
            return 0;
        if (diff % table.elemSize != 0)
            return 0;
        int diff2 = off1 - off3;
        if (diff2 % table.elemSize != 0)
            return 0;
        for (int i = 0; i < table.rows; ++i) {
            long o;
            if (!PpSsaIsMemLeaf(table.chain[i][0]->dst, &o))
                return 0;
            if (off1 == o)
                return 0;
        }
        if (PpSsaTup1Dominates2(store, table.end[0])) {
            table.end[0] = store;
            return 1;
        }
        if (PpSsaTup1Dominates2(store, table.last)) {
            table.last = store;
            table.chain[table.rows][0] = store;
            ++table.rows;
        }
        return 1;
    }
    ThreadState *tls = TLS;
    int defNo = store->src->def->defNo;
    SsaDefUses *info = tls->defUses + (defNo >> 2);
    if (index == 0) {
        if (info->count == 1)
            return 1;
        if (table.elemSize * (int)info->count < table.total)
            return 0;
        if (!PpSsaCanBroadcast(store->src->def->def, &table))
            return 0;
        return 1;
    }
    if (info->count == (unsigned)table.chain[0][0]->src->def->defNo)
        return 1;
    return 0;
}

