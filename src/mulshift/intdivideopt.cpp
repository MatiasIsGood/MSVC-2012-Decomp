// mulshift.obj: when an integer divide by a constant can be rewritten as a multiply and shifts.

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 0x04: the divisor
    char field_8[0x28 - 0x08];
    int low;                        // 0x28: the low word of the divisor's value
    int high;                       // 0x2c
    Tuple *src;                     // 0x30
};

inline int Abs(int v)
{
    if (v < 0)
        return -v;
    return v;
}

// The rewrite needs a divisor that is not zero and not a power of two.
// @ 0x101583c0 forced 0,1,3,4,7,8,9,10,2,5,6
int __fastcall MsIntDivideOptimization(Tuple *t)
{
    Tuple *d = t->src->next;
    if (*(__int64 *)&d->low != 0) {
        int v = d->low;
        if (!(Abs(v) > 0 && ((Abs(v) - 1) & Abs(v)) == 0))
            return 1;
    }
    return 0;
}
