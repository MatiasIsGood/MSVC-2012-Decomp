// Find the first block whose references extend beyond its candidate interval.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs, *uses;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear, weight;
    int stopsInside;
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    char pad_f64c[4];
    unsigned *blockOf;
    char pad_f654[0x14];
    tagNCOLRANGE *intervals;
};
__declspec(thread) AllocatorTls tls_0;

// @ 0x10190e50 open 79% regalloc: the original holds the TLS base in edi and the range in esi. This build saves edi later and keeps the block map in ebx across the list scans.
int NColEstablishBounds(tagNCOLREGION *region, int count, unsigned first, unsigned last,
                        unsigned *outFirst, unsigned *outLast)
{
    tagNCOLRANGE *interval = tls_0.intervals;
    unsigned firstBlock = tls_0.blockOf[first];
    unsigned lastBlock = tls_0.blockOf[last];
    unsigned savedLo = 0, savedHi = 0;
    int i = 0;
    for (unsigned b = firstBlock; b <= lastBlock; ++b) {
        BlockData *block = tls_0.data + b;
        unsigned start = block[0].start;
        unsigned end = block[1].start - 1;
        while (i < count && interval->end < start) {
            ++i;
            ++interval;
        }
        if (i == count)
            break;
        unsigned begin = interval->begin;
        if (begin > end)
            continue;

        unsigned lo = ~0u;
        unsigned hi = 0;
        for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next) {
            unsigned pos = u->position;
            if (tls_0.blockOf[pos] != b) {
                if (tls_0.blockOf[pos] > b)
                    break;
                continue;
            }
            if (pos < lo)
                lo = pos;
            hi = pos;
        }
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next) {
            unsigned pos = d->position;
            if (tls_0.blockOf[pos] != b) {
                if (tls_0.blockOf[pos] > b)
                    break;
                continue;
            }
            if (pos < lo)
                lo = pos;
            if (pos > hi)
                hi = pos;
        }
        if (hi) {
            if (begin > lo || interval->end < hi) {
                *outFirst = lo;
                *outLast = hi;
                return 1;
            }
            savedLo = lo;
            savedHi = hi;
        }
    }
    *outFirst = savedLo;
    *outLast = savedHi;
    return 0;
}
