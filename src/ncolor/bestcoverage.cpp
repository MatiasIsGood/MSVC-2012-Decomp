// build: ltcg /GS /O2
// Which register covers the most of a region when none is free over all of it.
#include "tuple.h"
#include <malloc.h>
#include <string.h>
#pragma intrinsic(memset)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL { MP_8 = 8 };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    union {
        tagSBV *head;                               // a sparse set
        BitWord *words;                             // a full one
    };
    signed char pool;                               // 0x4
};

struct tagSYM {
    char pad_0[0x20];
    unsigned index;                                 // 0x20
    char pad_24[0x40];
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    char pad_1c[8];
    unsigned first;                                 // 0x24, where the candidate first appears in it
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x14];
    tagNCOLTUPNUMLIST *appears;                     // 0x1c, definitions and uses in order
};

struct tagBLOCK;
struct Arc {
    Arc *nextSuccessor;
    Arc *nextPredecessor;                           // 0x4
    tagBLOCK *from;                                 // 0x8
    tagBLOCK *to;                                   // 0xc
};
struct tagBLOCK {
    char pad_0[8];
    Arc *predecessors;                              // 0x8
    Arc *successors;                                // 0xc
    char pad_10[0xa8];
    unsigned number;                                // 0xb8
    char pad_bc[0x14];
    __int64 count;                                  // 0xd0, how often it ran in the recorded profile
};
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};

// Blocks in which one register is free, joined along the arcs between them.
struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;                                    // 0x4
    unsigned firstBlock;                            // 0x8
    unsigned lastBlock;                             // 0xc
    unsigned start;                                 // 0x10
    unsigned end;                                   // 0x14
    int benefit;                                    // 0x18, the weight of the appearances it covers
    int cost;                                       // 0x1c, the weight of the loads on the way in
};
// What the clusters have of a block.
struct BlockCluster {
    unsigned entry;                                 // the cluster that has its entry
    unsigned exit;                                  // 0x4, the one that goes on out of it
    unsigned start;                                 // 0x8
    unsigned stop;                                  // 0xc
    int marked;                                     // 0x10, still to be visited
    int passThrough;                                // 0x14, joined though the candidate does not appear in it
};
struct tagNCOLRANGE;
enum { NUM_REGS = 364, MANY_APPEARANCES = 1000 };

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;             // optimise for speed
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) unsigned *tls_f650;       // the number of the block a tuple is in
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) tagNCOLTUPRGN **tls_f65c; // for each block and register, the free range to start at
extern __declspec(thread) tagNCOLRANGE *tls_f668;
extern __declspec(thread) unsigned *tls_f674;       // the depth at a position
extern __declspec(thread) tagNCOLTUPRGN **tls_f678; // the region's range that a block or an appearance starts in
extern __declspec(thread) unsigned tls_f67c;        // the number of tuples
extern __declspec(thread) BlockCluster *tls_f680;
extern __declspec(thread) tagNCOLTUPNUMLIST **tls_f684; // a block's appearances
extern __declspec(thread) unsigned tls_f690;        // the number of blocks
extern __declspec(thread) int (*tls_f6b0)(tagBLOCK *, unsigned); // may a block without an appearance join
extern __declspec(thread) int tls_1073c;            // 2: a recorded profile is in use
extern __declspec(thread) tagSYM *tls_113f4;        // the physical registers

tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
void BvFreePbv(tagBV *);
const unsigned long *NColMdGetRegOrder(tagSYM *);
void NColGetPhysregAvail(tagBV *, tagSYM *, unsigned, unsigned);
int NColCanUsePhysregAtStartPoint(unsigned, tagSYM *, tagNCOLLIFETIME *);
int NColCanUsePhysregAtEndPoint(unsigned, tagSYM *, tagNCOLLIFETIME *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
int NColRegAvailAtExit(tagSYM *, unsigned);
unsigned NColMarkSuccessors(unsigned, tagSYM *, unsigned, unsigned, unsigned);
tagNCOLCLUSTER *NColMergeClusters(tagNCOLCLUSTER *, tagNCOLCLUSTER *, unsigned, int);
int NColCopyClusterToRangesArray(tagNCOLRANGE *, tagNCOLCLUSTER *);
unsigned NColFillInRangesAppears(tagNCOLTUPNUMLIST *, tagNCOLRANGE *, int);

// The tables below are never null; saying so where a reader takes one keeps its load at the reading.
static __forceinline unsigned FirstPosition(unsigned block)
{
    BlockData *data = tls_f648;
    __assume(data != 0);
    return data[block].firstPosition;
}

static __forceinline int TestSparse(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= base) {
            if (node->firstBit != base)
                return 0;
            return (node->bits & BIT_masks[bit & 63]) != 0;
        }
    return 0;
}
static __forceinline int TestFull(tagBV *bv, unsigned long bit)
{
    return (bv->words[bit >> 6] & BIT_masks[bit & 63]) != 0;
}
static __forceinline void SetFull(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] |= BIT_masks[bit & 63];
}
static __forceinline void ClearFull(tagBV *bv, unsigned long bit)
{
    bv->words[bit >> 6] &= BIT_clear_masks[bit & 63];
}
static __forceinline int FavorSpeed()
{
    return tls_dcf4 && !FWvmSafe && tls_dd08;
}

static __forceinline tagNCOLTUPRGN *FreeRangeAt(unsigned row)
{
    tagNCOLTUPRGN **table = tls_f65c;
    __assume(table != 0);
    return table[row];
}

// The first free range of a register that overlaps [first, last].
static __forceinline tagNCOLTUPRGN *FirstOverlapping(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_f650[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = FreeRangeAt(row);
    for (++block; block < tls_f690; ++block) {
        row += NUM_REGS;
        tagNCOLTUPRGN *later = FreeRangeAt(row);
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

// Whether the instruction at a position writes the register.
static __forceinline int Writes(unsigned position, tagSYM *reg)
{
    Tuple *t = tls_f654[position];
    return (t->flags & TUPLE_IS_INSTR) && NColPhysregInOprList(t->dst, position, reg);
}
static __forceinline int CanUseAtEnd(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = tls_f654[position];
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!NColPhysregInOprList(t->dst, position, reg))
        return 1;
    if (Tuple::FindDstSym(t, life->sym))
        return 0;
    return 1;
}

// For each register of the candidate's order that is usable, the blocks in which it is free grow into clusters from the
// places where the candidate appears. The register whose best cluster saves the most wins, the first one on a tie; that
// cluster's pieces go to tls_f668, their number to *pieces.
// @ 0x1006a030 open 87% layout: whole body, /O2 and a whole-program link (81% without the link, 74% at /O1). The original's cold piece holds only what never ran in its profile: tls_1073c == 2, the two `end - 1` arms, blockCount > entryCount. Left: block order, registers and slots (c2 splits nearly every value here), position * 4 kept as a shared value
tagSYM *NColBestCoverage(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned first, unsigned last,
                         int *pieces)
{
    memset(&tls_f678[first], 0, (last - first + 1) * sizeof(*tls_f678));
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next) {
        tls_f678[range->start] = range;
        unsigned lastOfRange = tls_f650[range->end];
        for (unsigned b = tls_f650[range->start] + 1; b <= lastOfRange; ++b)
            tls_f678[FirstPosition(b)] = range;
    }
    tagNCOLTUPNUMLIST *appears = life->appears;
    while (appears->position != region->first)
        appears = appears->next;

    unsigned firstBlock = tls_f650[first];
    unsigned lastBlock = tls_f650[last];
    tagBV *uncovered = FbvCreate(MP_8, tls_f67c);   // the appearances that no cluster has yet
    tagBV *avail = FbvCreate(MP_8, last - first + 3); // where the register is free, from first - 1 on
    tagSYM *best = 0;
    int listed = 0;
    unsigned count = 0;
    int bestScore = 0x80000000;
    const unsigned long *order = NColMdGetRegOrder(life->sym);
    for (unsigned i = 0, number; (number = order[i]) != 0; ++i) {
        if (!TestSparse(useable, number))
            continue;
        tagSYM *reg = &tls_113f4[number];
        memset(&tls_f680[firstBlock], 0, (lastBlock - firstBlock + 1) * sizeof(*tls_f680));
        for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next)
            SetFull(uncovered, def->position);
        for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next)
            SetFull(uncovered, use->position);
        NColGetPhysregAvail(avail, reg, first - 1, last + 1);

        if (!listed) {
            memset(&tls_f684[firstBlock], 0, (lastBlock - firstBlock + 1) * sizeof(*tls_f684));
            tagNCOLTUPRGN *range = region->ranges;
            tagNCOLTUPNUMLIST *tail = 0;
            unsigned tailBlock = 0;
            for (tagNCOLTUPNUMLIST *a = appears; a; a = a->next) {
                unsigned position = a->position;
                if (position > last)
                    break;
                if (!FbvTestBit(uncovered, position))
                    continue;
                while (range->end < position)
                    range = range->next;
                tls_f678[position] = range;
                tagNCOLTUPNUMLIST *node = (tagNCOLTUPNUMLIST *)_alloca(sizeof(*node));
                node->position = position;
                node->next = 0;
                unsigned block = tls_f650[position];
                if (block == tailBlock)
                    tail->next = node;
                else
                    tls_f684[block] = node;
                ++count;
                tailBlock = block;
                tail = node;
            }
            listed = 1;
        }

        unsigned nextId = 1;
        tagNCOLCLUSTER *clusters = 0;
        for (tagNCOLTUPNUMLIST *a = appears; a; a = a->next) {
            unsigned position = a->position;
            if (position > last)
                break;
            if (!TestFull(uncovered, position))
                continue;
            unsigned offset = position - first;
            if (!TestFull(avail, offset + 1))
                continue;
            if (!TestFull(avail, offset) && !NColCanUsePhysregAtStartPoint(position, reg, life))
                continue;
            if (!TestFull(avail, offset + 2) && !NColCanUsePhysregAtEndPoint(position, reg, life))
                continue;
            tagNCOLTUPRGN *free = FirstOverlapping(reg, position, position);
            if (free->start == position && !NColCanUsePhysregAtStartPoint(position, reg, life))
                continue;
            if (free->end == position && !NColCanUsePhysregAtEndPoint(position, reg, life))
                continue;

            tagNCOLCLUSTER *cluster = (tagNCOLCLUSTER *)_alloca(sizeof(*cluster));
            cluster->next = clusters;
            unsigned id = nextId++;
            cluster->id = id;
            clusters = cluster;
            unsigned block = tls_f650[position];
            cluster->firstBlock = block;
            cluster->lastBlock = block;
            tagNCOLTUPRGN *range = tls_f678[position];
            unsigned start;
            if (NColIsNoLoadDef(life, position)) {
                start = position;
                cluster->cost = 0;
            } else {
                start = FirstPosition(block);
                if (start < range->start)
                    start = range->start;
                if (start <= free->start) {
                    start = free->start;
                    if (!NColCanUsePhysregAtStartPoint(start, reg, life))
                        ++start;
                }
                cluster->cost = FavorSpeed() ? 1 << 2 * tls_f674[position] : 1;
            }
            cluster->start = start;
            if (start == FirstPosition(block))
                tls_f680[block].entry = id;

            unsigned end = range->end;
            unsigned freeEnd = free->end;
            unsigned blockEnd = FirstPosition(block + 1) - 1;
            int goesOn;
            if (blockEnd <= end) {
                goesOn = 1;
                end = blockEnd;
            } else {
                goesOn = 0;
            }
            if (freeEnd <= end) {
                end = freeEnd;
                if (!NColCanUsePhysregAtEndPoint(end, reg, life)) {
                    end = freeEnd - 1;
                    goesOn = 0;
                } else if (freeEnd == blockEnd) {
                    if (Writes(freeEnd, reg))
                        goesOn = 0;
                } else {
                    goesOn = 0;
                }
            }
            cluster->end = end;
            tagNCOLTUPNUMLIST *u = tls_f684[block];
            while (u && u->position < start)
                u = u->next;
            int benefit = 0;
            for (; u && u->position <= end; u = u->next) {
                ClearFull(uncovered, u->position);
                ++benefit;
            }
            if (FavorSpeed())
                benefit <<= 2 * tls_f674[end];
            cluster->benefit = benefit;

            if (goesOn && tls_dcf4 && !FWvmSafe) {
                tls_f680[block].exit = id;
                tls_f680[block].start = start;
                unsigned next;
                for (unsigned b = NColMarkSuccessors(block, reg, id, first, last); b <= lastBlock; b = next) {
                    next = b + 1;
                    if (!tls_f680[b].marked)
                        continue;
                    tls_f680[b].marked = 0;
                    if (tls_f680[b].entry && tls_f680[b].entry != id) {
                        clusters = NColMergeClusters(clusters, cluster, b, 1);
                        continue;
                    }
                    unsigned blockStart = FirstPosition(b);
                    tagNCOLTUPRGN *free = FirstOverlapping(reg, blockStart, blockStart);
                    unsigned end = tls_f678[blockStart]->end;
                    unsigned freeEnd = free->end;
                    unsigned blockEnd = FirstPosition(b + 1) - 1;
                    int goesOn;
                    if (blockEnd <= end) {
                        goesOn = 1;
                        end = blockEnd;
                    } else {
                        goesOn = 0;
                    }
                    if (freeEnd <= end) {
                        end = freeEnd;
                        if (!CanUseAtEnd(freeEnd, reg, life)) {
                            end = freeEnd - 1;
                            goesOn = 0;
                        } else if (freeEnd == blockEnd) {
                            if (Writes(freeEnd, reg))
                                goesOn = 0;
                        } else {
                            goesOn = 0;
                        }
                    }
                    if (!goesOn) {
                        if (!tls_f684[b] || tls_f684[b]->position > end)
                            continue;
                    }

                    // How the block is reached: from outside the cluster, by a load, or from other clusters.
                    tagBLOCK *blk = tls_f64c[b];
                    __int64 entryCount = 0;
                    int passThrough = 0;
                    int entries = 0;
                    int others = 0;
                    for (Arc *arc = blk->predecessors; arc; arc = arc->nextPredecessor) {
                        tagBLOCK *from = arc->from;
                        unsigned n = from->number;
                        if (n < firstBlock || n > lastBlock) {
                            entryCount += tls_1073c == 2 && FavorSpeed() ? from->count : 1;
                            ++entries;
                        } else if (tls_f680[n].exit == id) {
                            if (tls_f680[n].passThrough)
                                passThrough = 1;
                        } else if (tls_f680[n].exit) {
                            ++others;
                        } else if (n < b || !NColRegAvailAtExit(reg, n)) {
                            entryCount += tls_1073c == 2 && FavorSpeed() ? from->count : 1;
                            ++entries;
                        }
                    }
                    int loads = 0;
                    if (entryCount) {
                        __int64 blockCount = tls_1073c == 2 && FavorSpeed() ? blk->count : 1;
                        loads = blockCount <= entryCount || !tls_f684[blk->number];
                    }
                    if (others && !loads && !passThrough) {
                        for (Arc *arc = blk->predecessors; arc; arc = arc->nextPredecessor) {
                            unsigned n = arc->from->number;
                            if (n >= firstBlock && n <= lastBlock && tls_f680[n].exit && tls_f680[n].exit != id)
                                clusters = NColMergeClusters(clusters, cluster, n, 0);
                        }
                    } else if (others || loads) {
                        entries += others;
                        if (passThrough)
                            continue;
                        if (!tls_f684[b]) {
                            if (tls_f6b0(blk, id))
                                continue;
                            passThrough = 1;
                        }
                    } else if (passThrough) {
                        if (tls_f684[b])
                            passThrough = 0;
                    }

                    tls_f680[b].entry = id;
                    if (b > cluster->lastBlock)
                        cluster->lastBlock = b;
                    if (b < cluster->firstBlock)
                        cluster->firstBlock = b;
                    tagNCOLTUPNUMLIST *u = tls_f684[b];
                    while (u && u->position < start)
                        u = u->next;
                    int benefit = 0;
                    for (; u && u->position <= end; u = u->next) {
                        FbvClrBit(uncovered, u->position);
                        ++benefit;
                    }
                    if (tls_dd08) {
                        benefit <<= 2 * tls_f674[end];
                        entries <<= 2 * tls_f674[end];
                    }
                    cluster->benefit += benefit;
                    if (benefit)
                        cluster->cost += entries;
                    if (!goesOn) {
                        tls_f680[b].stop = end;
                        continue;
                    }
                    tls_f680[b].exit = id;
                    tls_f680[b].passThrough = passThrough;
                    for (Arc *arc = tls_f64c[b]->successors; arc; arc = arc->nextSuccessor) {
                        unsigned n = arc->to->number;
                        unsigned start = FirstPosition(n);
                        if (start > last || start < first || !tls_f678[start])
                            continue;
                        if (tls_f680[n].entry == id)
                            continue;
                        if (!FirstOverlapping(reg, start, start))
                            continue;
                        if (n < next)
                            next = n;
                        tls_f680[n].marked = 1;
                    }
                }
                if (count > MANY_APPEARANCES)
                    break;
            } else if (tls_f680[block].entry == id) {
                tls_f680[block].stop = end;
            }
        }

        int score = 0x80000000;
        tagNCOLCLUSTER *bestCluster = 0;
        for (tagNCOLCLUSTER *c = clusters; c; c = c->next) {
            if (c->benefit - c->cost > score) {
                score = c->benefit - c->cost;
                bestCluster = c;
            }
        }
        if (score > bestScore) {
            best = reg;
            bestScore = score;
            *pieces = NColCopyClusterToRangesArray(tls_f668, bestCluster);
            if (count > MANY_APPEARANCES)
                break;
        }
    }
    BvFreePbv(uncovered);
    BvFreePbv(avail);
    if (best)
        NColFillInRangesAppears(appears, tls_f668, *pieces);
    return best;
}
