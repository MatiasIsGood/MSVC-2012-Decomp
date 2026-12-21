extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Selector {
    char field_0[8];
    unsigned int field_8;
    int field_c;
};

// @ 0x102164b0 forced reg ac esi; reg af edx; reg bf ecx
int __cdecl PGUSortSelector(const void *pa, const void *pb)
{
    const Selector *a = (const Selector *)pa;
    const Selector *b = (const Selector *)pb;
    int ac = a->field_c;
    unsigned af = a->field_8, bf = b->field_8;
    int bc = b->field_c;
    _ReadWriteBarrier(); // Snapshot all four fields before the first comparison.
    if (ac >= bc && (ac > bc || af > bf))
        return -1;
    if (af == bf && ac == bc)
        return 0;
    return 1;
}
