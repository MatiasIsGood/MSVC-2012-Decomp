// MsFindSequence: the cheapest shift/lea/add sequence for a multiplier within a cost budget, memoised
// in the 511-bucket hash table (mulshift.obj).
// @ 0x10195970 open 86% frame: original aligns ESP to eight (and esp,-8) and keeps only s, the quotient and s+1 in 5 dwords; ours has no alignment and spills the quotient high half and k (sub esp,0x1c); block order follows the profile

enum MulOp {
    MO_NONE = 0,
    MO_1 = 1,
    MO_ADDSH = 2,
    MO_SUBSH = 3,
    MO_RSUBSH = 4,
    MUL_8 = 8,
    MUL_9,
    MUL_A,
    MUL_B,
    MUL_C,
    MUL_D
};

struct msnode {
    msnode *previous;       // 0x00
    int field_4;            // 0x04
    __int64 value;          // 0x08
    unsigned cost;          // 0x10
    MulOp op;               // 0x14
    msnode *next;           // 0x18
};

// The compiler's thread block; only the multiply-shift hash table is read here.
struct MulshiftTls {
    char pad_0[0xf600];
    msnode **hashTable;     // 0xf600
};
extern __declspec(thread) MulshiftTls tls_0;
extern unsigned g_1001cb0c[];

msnode *MsLookup(msnode **table, __int64 value);
void MsTryOption(__int64 value, msnode *node, MulOp op, __int64);
__int64 MsMakeOdd(__int64 n, __int64 *shift);
MulOp MsFindLea(__int64 factor);

msnode *__fastcall MsFindSequence(__int64 n, unsigned budget)
{
    msnode *node = MsLookup(tls_0.hashTable, n);
    __int64 s, m, k;

    if (node->previous != 0 || node->cost != 500)
        return node;
    node->cost = budget;
    if (n <= 0) {
        for (s = 8; s >= 2; s >>= 1) {
            if (s >= n && n % (s + 1) == 0)
                MsTryOption(n / (s + 1), node, MsFindLea(s + 1), 0);
        }
        m = MsMakeOdd(1 - n, &k);
        MsTryOption(m, node, MO_RSUBSH, k);
        m = MsMakeOdd(n + 1, &k);
        MsTryOption(m, node, MO_SUBSH, k);
    } else {
        for (s = 8; s >= 2; s >>= 1) {
            if (s <= n && n % (s + 1) == 0)
                MsTryOption(n / (s + 1), node, MsFindLea(s + 1), 0);
        }
        m = MsMakeOdd(n - 1, &k);
        MsTryOption(m, node, MO_ADDSH, k);
        m = MsMakeOdd(n + 1, &k);
        MsTryOption(m, node, MO_SUBSH, k);
    }
    if (node->previous == 0)
        node->cost = 500;
    return node;
}
