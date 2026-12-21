// The first tup of the loop a tup belongs to.
struct tagNCOLBLOCKDATA {
    char field_0[0x24];
    unsigned loopStart;                             // 0x24
    char field_28[0xc];                             // total 0x34
};

extern __declspec(thread) tagNCOLBLOCKDATA *tls_f648;
extern __declspec(thread) unsigned *tls_f670;       // tup -> enclosing loop level

// @ 0x100c86c0 forced reg blocks esi; reg levels edx; reg res edi; reg best ebx; reg t200 edx; reg t195 eax
unsigned NColGetLoopStart(unsigned tup)
{
    tagNCOLBLOCKDATA *blocks = tls_f648;
    unsigned *levels = tls_f670;
    unsigned res = blocks[tup].loopStart;
    --tup;
    __assume(tup != (unsigned)-1); // The predecessor exists; keep its index separate.
    tagNCOLBLOCKDATA *cur = &blocks[tup];
    unsigned best = levels[res];
    unsigned at = cur->loopStart;
    while (best <= levels[at]) {
        res = at;
        cur--;
        at = cur->loopStart;
    }
    return res;
}
