// The same two-way range walk appears inline in bestcoverage.cpp.
struct tagSYM {
    char pad_0[0x20];
    unsigned index;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};

enum { NUM_REGS = 0x16c };
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) tagNCOLTUPRGN **tls_f65c;
extern __declspec(thread) unsigned tls_f690;

// @ 0x100c9120 open 82% regalloc: the build hoists the TLS table and limit, while the original keeps the TLS base at ebp-4 and the row offset in ebx.
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_f650[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = tls_f65c[row];
    for (++block; block < tls_f690; ++block) {
        row += NUM_REGS;
        tagNCOLTUPRGN *later = tls_f65c[row];
        if (later && first <= later->end) {
            if (first > (later->end + avail->start) / 2) {
                tagNCOLTUPRGN *found = 0;
                for (; later && later->end >= first; later = later->prev)
                    if (later->start <= last)
                        found = later;
                return found;
            }
            break;
        }
    }
    do {
        if (avail->start > last)
            return 0;
        if (avail->end >= first)
            return avail;
        avail = avail->next;
    } while (avail);
    return 0;
}
