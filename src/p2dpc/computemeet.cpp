struct PointsToAnalysis {
    union AddrOf {
        struct { unsigned first; unsigned second; } pair;
        unsigned words[2];
    };
    unsigned field_0, count;
private:
    void __thiscall ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b);
};

// @ 0x1022c8c0 open 79% regalloc: the original spills this to ebp-4 and the incoming high word to ebp+8, keeping the index in edx. The build spills the low word instead.
void __thiscall PointsToAnalysis::ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b)
{
    unsigned i = 0;
    while (i < count) {
        const AddrOf other = b[i];
        unsigned x = a[i].pair.first;
        if (x != other.pair.first || a[i].pair.second != other.pair.second) {
            if (!(x | a[i].pair.second)) {
                a[i] = other;
            } else if (other.pair.first | other.pair.second) {
                a[i].pair.first = 0xffffffff;
                a[i].pair.second = 0;
            }
        }
        ++i;
    }
}
