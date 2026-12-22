// Check whether two value numbers differ by an integer constant.
struct Constant {
    char pad_0[0x28];
    unsigned __int64 value;
};
struct Value {
    unsigned char kind;
    char pad_1[3];
    union { int opcode; Constant *constant; };
    unsigned lhs, rhs;
};
extern __declspec(thread) Value *tls_ecb4;

// @ 0x100a49f0 open 80% layout: constant loads, negation and the reverse comparison have different fallthrough paths
int __fastcall ItfCSEConstDiff(unsigned a, unsigned b, long *difference)
{
    if (a == b) {
        *difference = 0;
        return 1;
    }
    Value *table = tls_ecb4;
    // Only addition permits the value number on either side.
    int sub_a = 0;
    if (table[a].kind == 3 && (table[a].opcode == 0x52c ||
            (sub_a = 1, table[a].opcode == 0x52d))) {
        unsigned c = table[a].rhs;
        if (table[a].lhs != b) {
            c = table[a].lhs;
            if (sub_a || table[a].rhs != b)
                return 0;
        }
        if (table[c].kind != 1)
            return 0;
        unsigned __int64 value = table[c].constant->value;
        *difference = (long)(sub_a ? -value : value);
        return 1;
    }
    int sub_b = 0;
    if (table[b].kind == 3 && (table[b].opcode == 0x52c ||
            (sub_b = 1, table[b].opcode == 0x52d))) {
        unsigned c = table[b].rhs;
        if (table[b].lhs != a) {
            c = table[b].lhs;
            if (sub_b || table[b].rhs != a)
                return 0;
        }
        if (table[c].kind != 1)
            return 0;
        unsigned __int64 value = table[c].constant->value;
        *difference = (long)(sub_b ? value : -value);
        return 1;
    }
    return 0;
}
