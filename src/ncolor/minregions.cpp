// build: ltcg
// Build the minimal tuple regions from the appearances and the live block boundaries.
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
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
    char pad[0x1c];
    tagNCOLTUPNUMLIST *appears;
};
struct tagNCOLMINLIVE {
    char pad[0xa];
    unsigned char entryKept, exitKept;
    char pad_c[4];
};
struct tagNCOLBLOCKDATA {
    char pad[0x24];
    unsigned start;
    char rest[0xc];
};

struct AllocatorState {
    char pad_0[0xf648];
    tagNCOLBLOCKDATA *blocks;
    char pad_f64c[4];
    unsigned *blockOf;
    char pad_f654[0x1c];
    unsigned *level;
    char pad_f674[0x18];
    tagNCOLMINLIVE *live;
    unsigned count;
};
__declspec(thread) AllocatorState tls_0;

extern "C" void *__cdecl memset(void *, int, size_t);
char *getmem(unsigned, unsigned);
tagNCOLTUPRGN *NColCheapRangesToMinTupleRegions(tagNCOLRANGE *, int, int);
tagNCOLRANGE *NColMinimizeRangeLiveness(tagNCOLLIFETIME *, tagNCOLRANGE *, int,
                                       unsigned, unsigned, unsigned, unsigned);

// @ 0x100c7bb0 open 91% regalloc: the original keeps the TLS base in esi and spills the appearance cursor. This build uses a 0x30 frame instead of 0x2c and places the single-block shortcut before the long path.
tagNCOLTUPRGN *NColRangesToMinTupleRegions(tagNCOLLIFETIME *life, tagNCOLRANGE *ranges, int n, int one)
{
    unsigned first = ranges->begin;
    unsigned firstBlock = tls_0.blockOf[first];
    unsigned last = ranges[n - 1].end;
    unsigned lastBlock = tls_0.blockOf[last];
    if (firstBlock == lastBlock &&
        (tls_0.level[first] == tls_0.level[first - 1] || tls_0.level[last] == tls_0.level[last + 1]))
        return NColCheapRangesToMinTupleRegions(ranges, n, one);

    memset(tls_0.live, 0, tls_0.count * sizeof(tagNCOLMINLIVE));
    tagNCOLRANGE *best = NColMinimizeRangeLiveness(life, ranges, n, first, last, firstBlock, lastBlock);
    tagNCOLTUPRGN *head = 0, *tail = 0;
    tagNCOLTUPNUMLIST *p = life->appears;
    for (int i = 0; i < n; ++i) {
        tagNCOLRANGE *r = &ranges[i];
        unsigned lo = r->begin;
        unsigned hi = r->end;
        unsigned b0 = tls_0.blockOf[lo], b1 = tls_0.blockOf[hi];
        for (;;) {
            // Start at the earlier of the next appearance and the first retained boundary.
            unsigned start = 0, block = 0;
            for (; p; p = p->next) {
                unsigned pos = p->position;
                if (pos < lo)
                    continue;
                if (pos <= hi) {
                    start = pos;
                    block = tls_0.blockOf[pos];
                }
                break;
            }
            for (unsigned b = b0; b <= b1; ++b) {
                unsigned pos;
                if (tls_0.live[b].entryKept) {
                    pos = tls_0.blocks[b].start;
                    if (pos < lo)
                        continue;
                } else if (tls_0.live[b].exitKept) {
                    pos = tls_0.blocks[b + 1].start - 1;
                    if (pos > hi)
                        break;
                } else {
                    continue;
                }
                if (pos < start || !start) {
                    block = b;
                    start = pos;
                }
                break;
            }
            if (!start)
                break;
            if (p && p->position == start)
                p = p->next;

            // Consume the block's appearances and extend across consecutive live boundaries.
            unsigned end = start;
            for (;;) {
                if (p && p->position <= hi && tls_0.blockOf[p->position] == block) {
                    end = p->position;
                    p = p->next;
                    continue;
                }
                unsigned exitPos = tls_0.blocks[block + 1].start - 1;
                if (exitPos > hi || !tls_0.live[block].exitKept)
                    break;
                if (!tls_0.live[block + 1].entryKept || block >= b1) {
                    end = exitPos;
                    break;
                }
                ++block;
                end = tls_0.blocks[block].start;
            }
            if (one && r != best && r->firstAppear == start && r->lastAppear == end &&
                tls_0.blockOf[start] == tls_0.blockOf[end] &&
                (!tls_0.live[block].exitKept || end != tls_0.blocks[block + 1].start - 1))
                break;

            tagNCOLTUPRGN *region = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
            region->start = start;
            region->end = end;
            if (tail) {
                tail->next = region;
                region->prev = tail;
            } else {
                head = region;
            }
            tail = region;
            lo = end + 1;
            if (lo > hi)
                break;
            b0 = tls_0.blockOf[lo];
        }
    }
    return head;
}
