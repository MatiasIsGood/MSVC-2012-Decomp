// Searching the other lifetimes' regions for one whose register is free over a window (a "gap").
typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};

enum tagMEMPOOL { MP_8 = 8 };

// A register symbol: the registers that alias it are chained from field_c through field_10.
struct tagSYM {
    unsigned short kind;                            // 0x0
    char pad_2[0xa];
    tagSYM *aliases;                                // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned long regnum;                           // 0x20
    int width;                                      // 0x24
    int offset;                                     // 0x28
    char pad_2c[0x38];
};

struct tagLOOP;
struct tagHOTZONE;

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x0
    char pad_4[0xa8];
    tagLOOP *loop;                                  // 0xac
    char pad_b0[4];
    tagHOTZONE *zone;                               // 0xb4
    unsigned cluster;                               // 0xb8
};

struct tagLOOP {
    char pad_0[0x18];
    tagBLOCK *lastBlock;                            // 0x18
    char pad_1c[0x30];
    unsigned flags;                                 // 0x4c
};

struct tagHOTZONE {
    char pad_0[0xc];
    tagBLOCK *first;                                // 0xc
    tagBLOCK *last;                                 // 0x10
};

struct BlockData {
    char pad_0[0x24];
    unsigned start;                                 // 0x24: the first point of the block
    char pad_28[0xc];
};

// A sorted list of points.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};

// A run of tuples in one region.
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                            // 0x0
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    tagNCOLREGION *next;                            // 0x0
    char pad_4[0xc];
    tagNCOLTUPRGN *runs;                            // 0x10
    tagNCOLTUPNUMLIST *field_14;                    // 0x14
    tagNCOLTUPNUMLIST *field_18;                    // 0x18
    tagSYM *reg;                                    // 0x1c
    char pad_20[0xc];
    unsigned start;                                 // 0x2c
    unsigned end;                                   // 0x30
};

struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;                         // 0x8
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    char pad_18[4];
    tagNCOLTUPNUMLIST *points;                      // 0x1c
    tagBV *field_20;                                // 0x20
    char pad_24[0x28];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};

struct tagNCOLLOAD {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    unsigned end;                                   // 0x14
    int field_18;
    int field_1c;
};

class Tuple {
public:
    char pad_0[0xd];
    unsigned char flags_d;
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
};

// Register symbols and the fields used by the coloring pass share the
// thread's compiler state. Offsets here are relative to its base at TLS+8.
struct TlsAt8 {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;                     // 0xf638
    unsigned field_f63c;
    BlockData *blockData;                           // 0xf640
    tagBLOCK **blocks;                              // 0xf644
    unsigned *blockOf;                              // 0xf648
    Tuple **tuples;                                 // 0xf64c
    char pad_f650[0x1c];
    unsigned *weights;                              // 0xf66c
    char pad_f670[0x40];
    unsigned count;                                 // 0xf6b0
    char pad_f6b4[0x113ec - 0xf6b4];
    tagSYM *regs;                                   // 0x113ec
};
extern __declspec(thread) TlsAt8 tls_8;

extern const BitWord BIT_masks[];

tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSBV *SbvAlloc(tagBV *);
void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
int NColZoneIsProblematic(tagHOTZONE *);
int LgIsParentLoop(tagLOOP *, tagLOOP *);
int NColPointReachesPoint(unsigned, unsigned);
int NColBlPostDominatesBl(unsigned, unsigned);
int NColEasyRecalc(unsigned);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColShouldRecalc(unsigned, tagSYM *);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// Two registers overlap when their bit ranges do.
#define OVERLAPS(a, b) ((a)->offset < (b)->offset + (b)->width && (b)->offset < (a)->offset + (a)->width)

// The bit vector's own lookups (bitvect/operations.cpp, bitvect/sets.cpp), which the original has inline here.
static inline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
    return 0;
}

static inline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    for (tagSBV *node = *link; node; node = *link) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    tagSBV *node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static inline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

static inline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

// The first point of the list inside [start, end], or 0.
static inline tagNCOLTUPNUMLIST *PointInWindow(tagNCOLTUPNUMLIST *list, unsigned start, unsigned end)
{
    for (; list; list = list->next) {
        if (list->position > end)
            return 0;
        if (list->position >= start)
            return list;
    }
    return 0;
}

// @ 0x10071950 open 94% layout: the frame size matches but spill slots and branches ranking gap costs differ
tagNCOLREGION *NColSearchForRegionWithGap(unsigned start, unsigned end, unsigned reg, tagBV *regs,
                                          tagNCOLLIFETIME **outLife, unsigned *outStart, unsigned *outEnd,
                                          tagSYM *sym)
{
    tagNCOLLOAD load = {};
    tagSBVNEXTPOS pos;

    // Every register that overlaps one of the wanted registers.
    tagBV *overlapping = BvAllocPbv(MP_8);
    overlapping->pool = 8;
    for (unsigned long r = SbvNextEx(regs, &pos); r != (unsigned long)-1; r = SbvNextEx(0, &pos)) {
        TlsAt8 *state = &tls_8;
        __assume(state != 0);
        tagSYM *phys = &state->regs[r];
        tagSYM *alias = phys->aliases;
        while (alias) {
            if (alias == phys || OVERLAPS(alias, phys))
                SetBit(overlapping, alias->regnum);
            alias = alias->nextAlias;
        }
    }

    // The hot zone around the window, if it has one.
    unsigned zoneStart;
    unsigned zoneEnd;
    tagHOTZONE *zone = tls_8.blocks[tls_8.blockOf[start]]->zone;
    if (zone && !NColZoneIsProblematic(zone)) {
        zoneStart = tls_8.blockData[zone->first->cluster].start;
        zoneEnd = tls_8.blockData[zone->last->cluster + 1].start - 1;
    } else {
        zoneStart = zoneEnd = 0;
    }

    tagNCOLREGION *best = 0;
    unsigned bestEnd = 0;
    unsigned bestStart = 0;
    int bestCost = 0x7fffffff;
    for (unsigned i = 1; i <= tls_8.count; i++) {
        tagNCOLLIFETIME *life = &tls_8.lifetimes[i];
        if (life->flags & 1)
            continue;
        for (tagNCOLREGION *region = life->regions; region; region = region->next) {
            tagSYM *avail = region->reg;
            if (!avail || !TestBit(overlapping, avail->regnum))
                continue;
            unsigned flags = life->flags;
            if (!(flags & 0x100) && !(region->start < start && region->end > end))
                continue;
            tagNCOLTUPRGN *run;
            for (run = region->runs; run; run = run->next) {
                if (run->start <= start && run->end >= end)
                    break;
            }
            if (!run)
                continue;
            if (PointInWindow(region->field_14, start, end) || PointInWindow(region->field_18, start, end))
                continue;
            unsigned *blockOf = tls_8.blockOf;
            if (blockOf[start] == blockOf[end]) {
                // Inside one block: no tuple of the window may read the register.
                Tuple **tuple = &tls_8.tuples[start];
                unsigned p = start;
                for (; p <= end; ++p, ++tuple) {
                    Tuple *t = *tuple;
                    if ((t->flags_d & 1) && Tuple::FindSrcRegInterf(t, avail))
                        break;
                }
                if (p <= end)
                    continue;
            }

            // A narrower register needs the rest of the wider one free too.
            unsigned low = 0;
            unsigned high = 0xffffffff;
            if ((avail->kind & 0xfff) < reg) {
                tagSYM *want = NColDesiredReg(avail, reg, regs);
                tagSYM *alias;
                for (alias = avail->aliases; alias; alias = alias->nextAlias) {
                    if ((alias == want || OVERLAPS(alias, want)) && alias != avail && !OVERLAPS(alias, avail)) {
                        tagNCOLTUPRGN *free = NColFindFirstOverlappingAvailRegion(alias, start, end);
                        if (!free || free->start > start || free->end < end)
                            break;
                        if (free->start > low)
                            low = free->start;
                        if (free->end < high)
                            high = free->end;
                    }
                }
                if (alias)
                    continue;
            }

            // The gap: from after the last point at or before the window to before the next one.
            unsigned previous = 0;
            tagNCOLTUPNUMLIST *following;
            following = life->points;
            while (following) {
                if (following->position > start)
                    break;
                previous = following->position;
                following = following->next;
            }
            unsigned gapStart = previous ? previous + 1 : region->start;

            // Do not start the gap inside a loop that ends before the window.
            tagBLOCK **blocks = tls_8.blocks;
            BlockData *data = tls_8.blockData;
            tagLOOP *loop = blocks[blockOf[gapStart]]->loop;
            while (loop) {
                tagBLOCK *last = loop->lastBlock;
                if (loop->flags & 1) {
                    for (tagBLOCK *b = last->next; b && LgIsParentLoop(loop, b->loop); b = b->next)
                        last = b;
                }
                unsigned after = data[last->cluster + 1].start;
                if (after >= start)
                    break;
                gapStart = after;
                loop = blocks[blockOf[after]]->loop;
            }

            unsigned gapEnd = following ? following->position - 1 : region->end;
            if (gapStart < low)
                gapStart = low;
            if (gapEnd > high)
                gapEnd = high;

            // Keep the gap inside the run of contiguous tuple ranges around the window.
            for (tagNCOLTUPRGN *r = run; r->end < gapEnd; r = r->next) {
                if (!r->next || r->end + 1 != r->next->start) {
                    gapEnd = r->end;
                    break;
                }
            }
            for (tagNCOLTUPRGN *r = run; r->start > gapStart; r = r->prev) {
                if (!r->prev || r->start - 1 != r->prev->end) {
                    gapStart = r->start;
                    break;
                }
            }

            // The cost of taking the register away: spilling the reaching definitions, unless the value can be recalculated.
            int cost = 0;
            bool needSpill = true;
            if (!(flags & 8) && life->defs && !life->defs->next) {
                unsigned p = life->defs->position;
                if (NColEasyRecalc(p)) {
                    cost = -1;
                    needSpill = false;
                } else if (NColCanRecalc(life, p) && NColShouldRecalc(p, sym)) {
                    load.end = gapEnd;
                    needSpill = !NColLoadCanBeRecalcd(life, &load, p);
                }
            }
            if (needSpill) {
                for (tagNCOLTUPNUMLIST *def = life->defs; def; def = def->next) {
                    if (SbvTestBit(life->field_20, def->position))
                        continue;
                    if (!NColPointReachesPoint(def->position, start))
                        continue;
                    unsigned *defBlockOf = tls_8.blockOf;
                    unsigned block = defBlockOf[def->position];
                    tagNCOLTUPNUMLIST *later;
                    for (later = def->next; later; later = later->next) {
                        if (later->position > start) {
                            later = 0;
                            break;
                        }
                        if (defBlockOf[later->position] == block ||
                            NColBlPostDominatesBl(defBlockOf[later->position], block))
                            break;
                    }
                    if (later)
                        continue;
                    cost += 1 << tls_8.weights[def->position];
                }
            }

            // Prefer a gap that covers the hot zone, then the cheapest, then the longest.
            bool covers = gapStart < zoneStart && gapEnd > zoneEnd;
            bool bestCovers = bestEnd > zoneEnd && bestStart < zoneStart;
            if (covers && !bestCovers ||
                covers == bestCovers &&
                    (cost < bestCost || cost == bestCost && gapEnd - gapStart > bestEnd - bestStart)) {
                bestCost = cost;
                best = region;
                bestEnd = gapEnd;
                bestStart = gapStart;
                *outLife = life;
            }
        }
    }
    SbvFree(overlapping);
    *outStart = bestStart;
    *outEnd = bestEnd;
    return best;
}
