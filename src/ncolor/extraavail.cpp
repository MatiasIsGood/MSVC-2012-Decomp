// Reverse NColAddToAvails for every register alias whose range was detached.
enum { NUM_REGS = 0x16c };
struct tagSYM {
    char pad_0[0x20];
    unsigned number;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLPHYSREGAVAILS {
    tagNCOLPHYSREGAVAILS *next;
    tagNCOLTUPRGN *range;
    tagSYM *reg;
};
struct AllocatorTls {
    char pad_0[0xf650];
    unsigned *blockOf;
    char pad_f654[8];
    tagNCOLTUPRGN **byBlock;
    char pad_f660[0x30];
    unsigned numBlocks;
    char pad_f694[0x48];
    tagNCOLPHYSREGAVAILS *saved;
};
__declspec(thread) AllocatorTls tls_0;
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x10069f20 forced 0,14,1,2,3,4,5,6,7,8,9,11,12,13,10
void NColRestoreExtraPhysAvail()
{
    for (tagNCOLPHYSREGAVAILS *item = tls_0.saved; item; item = item->next) {
        tagSYM *reg = item->reg;
        tagNCOLTUPRGN *saved = item->range;
        unsigned first = saved->start;
        unsigned last = saved->end;
        tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(reg, first, last);
        if (!r)
            continue;

        if (r->start <= first) {
            if (r->end >= last) {
                saved->end = r->end;
                r->end = first;
                saved->start = last;
                saved->next = r->next;
                saved->prev = r;
                r->next->prev = saved;
                r->next = saved;
                unsigned b = tls_0.blockOf[last] + 1;
                unsigned index = reg->number;
                for (; b < tls_0.numBlocks; ++b) {
                    // Naming the slot keeps the original base and index order in both accesses.
                    unsigned slot = b * NUM_REGS + index;
                    if (tls_0.byBlock[slot] != r)
                        break;
                    tls_0.byBlock[slot] = saved;
                }
            } else {
                r->end = first;
            }
        } else {
            r->start = last;
        }
    }
    tls_0.saved = 0;
}
