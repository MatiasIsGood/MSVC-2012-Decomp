struct PointsToAnalysis {
    union AddrOf {
        unsigned __int64 bits;                      // 0: nothing known yet, 0xffffffff: more than one address
        struct { unsigned first; unsigned second; } pair;
    };
    unsigned field_0, count;
private:
    void __thiscall ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b);
};

// @ 0x1022c8c0 forced spill _other$2; order 2 4 < 1
void __thiscall PointsToAnalysis::ComputeSymToAddrMeet(AddrOf *a, const AddrOf *b)
{
    for (unsigned i = 0; i < count; ++i) {
        const AddrOf other = b[i];
        if (a[i].bits != other.bits) {
            if (a[i].bits == 0)
                a[i] = other;
            else if (other.bits != 0)
                a[i].bits = 0xffffffff;
        }
    }
}
