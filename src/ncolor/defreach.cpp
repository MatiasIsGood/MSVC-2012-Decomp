// Propagate a reaching definition through the blocks in the requested interval.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;
};
struct tagBLOCK;
struct Arc {
    Arc *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char pad_0[8];
    Arc *preds;
    char pad_c[0xb8 - 0xc];
    unsigned number;
};
struct DefinitionInfo {
    unsigned first, last;
    char pad_8[2];
    unsigned char reachesEntry;
    char pad_b;
    unsigned char reachesExit;
    char pad_d[3];
};
struct AllocatorTls {
    char pad_0[0xf64c];
    tagBLOCK **blocks;
    unsigned *blockOf;
    char pad_f654[0x38];
    DefinitionInfo *defs;
};
__declspec(thread) AllocatorTls tls_0;

// @ 0x100ca0d0 open 94% regalloc: the original keeps the TLS base in esi and sends the search for the next definition to a cold block. This build uses ebx and inlines that search in the hot path.
int NColDefReachesPoint(tagNCOLLIFETIME *life, unsigned def, unsigned point,
                        unsigned firstBlock, unsigned lastBlock)
{
    unsigned dest = tls_0.blockOf[point];
    unsigned src = tls_0.blockOf[def];
    if (dest == src) {
        if (def < point) {
            if (def == tls_0.defs[src].last)
                return 1;
            if (point > tls_0.defs[src].last)
                return 0;
            // This is a known definition with a later definition in the same block.
            tagNCOLTUPNUMLIST *d = life->defs;
            while (d && d->position != def)
                d = d->next;
            return d->next->position >= point;
        }
        if (point > tls_0.defs[dest].first)
            return 0;
    }
    if (def != tls_0.defs[src].last ||
        (point > tls_0.defs[dest].first && tls_0.defs[dest].first))
        return 0;

    tls_0.defs[src].reachesExit = 1;
    int changed;
    do {
        changed = 0;
        for (unsigned i = firstBlock; i <= lastBlock; ++i) {
            if (tls_0.defs[i].reachesEntry)
                continue;
            for (Arc *a = tls_0.blocks[i]->preds; a; a = a->nextIn) {
                unsigned p = a->from->number;
                if (p >= firstBlock && p <= lastBlock && tls_0.defs[p].reachesExit) {
                    tls_0.defs[i].reachesEntry = 1;
                    if (!tls_0.defs[i].reachesExit && !tls_0.defs[i].first) {
                        changed = 1;
                        tls_0.defs[i].reachesExit = 1;
                    }
                    break;
                }
            }
        }
    } while (changed);

    int result = tls_0.defs[dest].reachesEntry;
    for (unsigned i = firstBlock; i <= lastBlock; ++i) {
        tls_0.defs[i].reachesExit = 0;
        tls_0.defs[i].reachesEntry = 0;
    }
    return result;
}
