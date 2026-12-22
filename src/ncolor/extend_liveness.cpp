// build: ltcg
// Extend a value back through its predecessor blocks to a known appearance.
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { MP_8 = 8 };
struct tagSYM {
    char pad_0[0x38];
    unsigned candidate;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char pad_8[8];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses, *appears;
};
struct tagBLOCK;
struct Edge {
    Edge *next, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    Edge *predecessors, *successors;
    char pad_10[0xa8];
    unsigned number;
};
struct BlockData {
    tagBV *liveIn, *liveOut;
    char pad_8[0x1c];
    unsigned first;
    char pad_28[0xc];
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *info;
    tagBLOCK **blocks;
    unsigned *blockOf;
};
__declspec(thread) AllocatorTls tls_0;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
unsigned long SbvNext(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagNCOLTUPRGN *NColInsertRange(tagNCOLLIFETIME *, unsigned, unsigned);
void NColMergeAdjacentRanges(tagNCOLTUPRGN *);

// The two walks are local to the link, as in walks.cpp.
__declspec(noinline) int NColBlIsSucc(tagBLOCK *succ, tagBLOCK *block)
{
    for (Edge *edge = block->successors; edge; edge = edge->next)
        if (edge->to == succ)
            return 1;
    return 0;
}

__declspec(noinline) tagNCOLTUPRGN *NColFindNearestRange(tagNCOLTUPRGN *range, unsigned pos)
{
    for (tagNCOLTUPRGN *p = range->next; p; p = p->next) {
        if (p->start > pos)
            return range;
        range = p;
    }
    return range;
}

static __forceinline tagBV *newSet()
{
    tagBV *set = BvAllocPbv(MP_8);
    set->pool = MP_8;
    return set;
}

static __forceinline void extendToPreds(unsigned block, unsigned bit, tagBV *pending)
{
    for (Edge *edge = tls_0.blocks[block]->predecessors; edge; edge = edge->nextPred) {
        unsigned pred = edge->from->number;
        tagBV *out = tls_0.info[pred].liveOut;
        if (!SbvTestBit(out, bit)) {
            SbvSetBit(out, bit);
            SbvSetBit(pending, pred);
        }
    }
}

// @ 0x10186880 open 92% regalloc: the work-list block number stays in esi, spilling the vector. The original keeps the vector in esi and uses a stack slot for the number.
void NColExtendLiveness(tagNCOLLIFETIME *life, unsigned pos)
{
    unsigned bit = life->sym->candidate;
    tagBV *pending = newSet();
    unsigned block = tls_0.blockOf[pos];
    BlockData *info = &tls_0.info[block];
    SbvSetBit(info->liveIn, bit);
    extendToPreds(block, bit, pending);
    NColInsertRange(life, info->first, pos);

    // A predecessor with an appearance only needs its last range extended.
    tagBV *known = newSet();
    SbvSetBit(known, block);
    for (tagNCOLTUPNUMLIST *p = life->appears; p; p = p->next)
        SbvSetBit(known, tls_0.blockOf[p->position]);

    // Other predecessors become live throughout the block.
    tagBV *through = newSet();
    while (pending->head) {
        unsigned b = SbvNext(pending);
        SbvClrBit(pending, b);
        if (SbvTestBit(known, b)) {
            unsigned last = tls_0.info[b + 1].first - 1;
            NColFindNearestRange(life->ranges, last)->end = last;
        } else {
            SbvSetBit(through, b);
            SbvSetBit(tls_0.info[b].liveIn, bit);
            extendToPreds(b, bit, pending);
        }
    }
    SbvFree(pending);
    SbvFree(known);

    // Walk the through blocks in order and join adjacent ranges across real edges.
    tagNCOLTUPRGN *range = 0;
    for (unsigned b = SbvNext(through); b != ~0u; b = SbvNext(0)) {
        tagBLOCK *current = tls_0.blocks[b];
        BlockData *data = &tls_0.info[b];
        if (range && range->end + 1 == data->first && NColBlIsSucc(current, current->prev))
            range->end = data[1].first - 1;
        else
            range = NColInsertRange(life, data->first, data[1].first - 1);
    }
    NColMergeAdjacentRanges(life->ranges);
    SbvFree(through);
}
