// Expand block boundary clusters into live ranges. A gap inside one
// block splits a live-through range at the local end and restart.
struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;
    unsigned first, last;
    unsigned start, end;
    unsigned field_18, field_1c;
};
struct ClusterSlot {
    unsigned first, last;
    unsigned start, end;
    char pad_10[8];
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    char pad_f64c[0xf680 - 0xf64c];
    ClusterSlot *slots;
};
__declspec(thread) AllocatorTls tls_0;
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear, weight;
    int stopsInside;
};

// @ 0x1018d6a0 open 79% regalloc: the original keeps out in esi and count in edi, reloading TLS for each single-block boundary check. Here count spills and the checks share a slot table load.
int NColCopyClusterToRangesArray(tagNCOLRANGE *out, tagNCOLCLUSTER *cluster)
{
    unsigned first = cluster->first;
    unsigned last = cluster->last;
    unsigned id = cluster->id;
    if (first == last && (tls_0.slots[first].first != id || tls_0.slots[first].last != id)) {
        out->stopsInside = tls_0.slots[first].last != id;
        out->begin = cluster->start;
        out->end = cluster->end;
        return 1;
    }

    int count = 0;
    for (unsigned i = first; i <= last; ++i) {
        if (tls_0.slots[i].first == id) {
            out->begin = tls_0.data[i].start;
            if (tls_0.slots[i].last == id) {
                if (tls_0.slots[i].end) {
                    out->stopsInside = 1;
                    out->end = tls_0.slots[i].end;
                    ++count;
                    ++out;
                    out->begin = tls_0.slots[i].start;
                }
                out->end = tls_0.data[i + 1].start - 1;
                out->stopsInside = 0;
            } else {
                out->end = tls_0.slots[i].end;
                out->stopsInside = 1;
            }
        } else if (tls_0.slots[i].last == id) {
            out->stopsInside = 0;
            out->begin = tls_0.slots[i].start;
            out->end = tls_0.data[i + 1].start - 1;
        } else {
            continue;
        }
        ++count;
        ++out;
    }
    return count;
}
