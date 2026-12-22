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
// @ 0x101583c0 open 82% schedule: two separate zero tests keep the divisor pointer in ecx and reach the shared xor/inc/ret like the original; its two negations are still cold blocks after the returns (js, common case falling through) and its zero test is a signed jle, which this build inlines and booleanises; forcing counts on the branch sites gives the cold negs but not the exact bytes
int __fastcall MsIntDivideOptimization(Tuple *t)
{
    Tuple *d = t->src->next;
    if (d->low == 0 && d->high == 0)
        return 0;
    int v = d->low;
    if (Abs(v) == 0)
        return 1;
    if ((Abs(v) & (Abs(v) - 1)) == 0)
        return 0;
    return 1;
}
