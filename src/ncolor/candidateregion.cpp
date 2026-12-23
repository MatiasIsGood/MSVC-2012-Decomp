// build: ltcg
// Deciding what happens to one region of a value's lifetime: it gets a register, is folded into the instructions that
// use it, is replaced by its memory home, or is split. The costs and benefits count an instruction in a loop of depth n
// as 4 to the power n.
#include "fleet/tuple_s003.h"

struct tagSYM {
    char pad_0[0x20];
    unsigned index;                                 // 0x20, its bit in a set of registers
    char pad_24[0x10];
    tagSYM *nextExtra;                              // 0x34, the next register that can be had by removing an instruction
    unsigned extraPosition;                         // 0x38, of that instruction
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

struct NColLoad {
    NColLoad *next;
    char pad_4[0x10];
    unsigned position;                              // 0x14
};

struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagSYM *reg;                                    // 0x1c
    NColLoad *loads;                                // 0x20
    unsigned start;                                 // 0x24
    unsigned end;                                   // 0x28
    unsigned first;                                 // 0x2c
    unsigned last;                                  // 0x30
    int margin;                                     // 0x34, how much the register is worth over defining the value again
    unsigned flags;                                 // 0x38
};

struct tagBV;
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    char pad_18[0xc];
    tagBV *field_24;                                // 0x24
    char pad_28[8];
    Tuple *field_30;                                // 0x30
    NColLoad *loads;                                // 0x34
    char pad_38[0x14];
    unsigned flags;                                 // 0x4c
};

struct ExtraInstr {
    char pad_0[8];
    unsigned position;                              // 0x8
};

// A register that becomes free when the instruction that keeps it busy goes away.
struct ExtraAvail {
    ExtraAvail *next;
    struct ExtraInstr *instr;                       // 0x4
    tagSYM *reg;                                    // 0x8
};

struct tagSBV {
    char pad_0[0xc];
    tagSBV *next;                                   // 0xc
};
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;                               // 0x4
};
struct Window { unsigned start, end; };
// Part of the thread's block.
struct AllocatorState {                             // addressed from its own start, at 8, by some functions
    char pad_0[0x448];
    tagSBV *firstNode[47];                          // 0x450 of the thread's block: free nodes of bit vectors, by pool
    tagSBV *lastNode[47];                           // 0x50c
    tagBV *freeVectors[47];                         // 0x5c8
    char pad_684[0xdcec - 0x67c];
    int optimize;                                   // 0xdcf4
    char pad_dcf8[0x10];
    int forSpeed;                                   // 0xdd08
    char pad_dd0c[0x1944];
    unsigned *blockOf;                              // 0xf650, the number of the block a tuple is in
    Tuple **tupleAt;                                // 0xf654, the tuple at a position
    char pad_f658[0x10];
    Window *window;                                 // 0xf668, what NColMakePhysregAvail or the search for a gap has freed
    char pad_f66c[8];
    unsigned *loopDepth;                            // 0xf674, at a position
    char pad_f678[0x64];
    ExtraAvail *extraAvail;                         // 0xf6dc
};
struct ThreadState {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadState tls_0;
struct tagNCOLUSEBENEFITS;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void SbvFree(tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned MdmDefCost(Tuple *);
tagBV *NColDeterminePhysregUseable(tagNCOLREGION *, tagSYM *, tagSYM **, unsigned *);
tagSYM *NColDeterminePhysregAvail(tagNCOLLIFETIME *, tagNCOLREGION *, tagBV *, unsigned, unsigned, tagSYM *, int *, int *);
int NColRecalcUsesExtraReg(tagNCOLLIFETIME *, unsigned);
int NColBenefitOfUsesInRange(tagNCOLUSEBENEFITS *, unsigned, unsigned, int *, tagNCOLLIFETIME *);
void NColFoldAwayRegion(tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);
int NColBuildRegionLoads(tagNCOLLIFETIME *, tagNCOLREGION *, tagSYM *, tagNCOLREGION *);
int NColDefContainsNoMem(Tuple *);
int NColIsLousyCoverage(tagNCOLREGION *, int, unsigned *, unsigned *, unsigned, unsigned);
tagNCOLREGION *NColSeparateProcessedRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *, int);
tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *, tagNCOLREGION *, tagBV *, unsigned, unsigned, int *, int);
int NColTryFoldUses(tagNCOLREGION *, tagNCOLLIFETIME *);
int NColSourceOfLoadCanBeFolded(tagNCOLREGION *, tagNCOLLIFETIME *);
int NColCanReplaceWithMem(tagNCOLREGION *, tagSYM *, tagBV *, Tuple *);
unsigned NColLastAppearInBlock(tagNCOLREGION *, unsigned);
void NColDoReplaceWithMem(tagNCOLREGION *, tagSYM *, tagNCOLLIFETIME *);
void NColDoLoadFold(tagNCOLREGION *, tagNCOLLIFETIME *);
tagNCOLREGION *NColSplitRegion(tagNCOLREGION *, unsigned);
int NColMdSpecialRegBenefit(Tuple *, tagSYM *);
tagSYM *NColMakePhysregAvail(tagSYM *, tagNCOLREGION *, tagBV *);

// Stand-ins for callees whose bodies the whole-program link has to see: those that get the address of a local only store
// through it, and NColMdSpecialRegBenefit writes nothing, so that the table of tuples is read once before the loop.
tagBV *BvAllocPbv(int);
__declspec(noinline) tagBV *NColDeterminePhysregUseable(tagNCOLREGION *region, tagSYM *sym, tagSYM **extras, unsigned *splitAt)
{
    tagBV *useable = BvAllocPbv(8);
    unsigned position = NColLastAppearInBlock(region, sym->index);
    *splitAt = position;
    *extras = sym->nextExtra;
    return useable;
}
__declspec(noinline) tagSYM *NColDeterminePhysregAvail(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned first,
                                  unsigned last, tagSYM *extras, int *whole, int *cost)
{
    int found = SbvTestBit(useable, first) && SbvTestBit(useable, last);
    tagSYM *reg = NColMakePhysregAvail(life->sym, region, useable);
    *cost = found;
    *whole = reg == extras;
    return reg;
}
__declspec(noinline) int NColIsLousyCoverage(tagNCOLREGION *region, int cost, unsigned *from, unsigned *to, unsigned first, unsigned last)
{
    unsigned position = NColLastAppearInBlock(region, first);
    *from = position;
    *to = NColLastAppearInBlock(region, last);
    return position == (unsigned)cost;
}
__declspec(noinline) tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned from,
                                   unsigned to, int *cost, int force)
{
    tagSYM *reg = NColMakePhysregAvail(life->sym, region, useable);
    if (SbvTestBit(useable, from) && SbvTestBit(useable, to) && force)
        *cost = reg->index;
    return reg;
}
__declspec(noinline) int NColBenefitOfUsesInRange(tagNCOLUSEBENEFITS *benefits, unsigned first, unsigned last, int *possible, tagNCOLLIFETIME *life)
{
    int total = NColRecalcUsesExtraReg(life, first) + NColRecalcUsesExtraReg((tagNCOLLIFETIME *)benefits, last);
    *possible = total != 0;
    return total;
}

// It leaves edx alone, and the caller counts on that.
__declspec(noinline) int NColDefContainsNoMem(Tuple *instr)
{
    for (Tuple *src = instr->src; src; src = src->next)
        if (src->kind == 2 || src->kind == 6)
            return 0;
    return 1;
}

__declspec(noinline) int NColMdSpecialRegBenefit(Tuple *instr, tagSYM *sym)
{
    for (Tuple *src = instr->src; src; src = src->next)
        if (src->kind == 7)
            return src->opcode != sym->index;
    return 0;
}
static __forceinline void ReturnVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = tls_0.state.freeVectors[pool];
    tls_0.state.freeVectors[pool] = bv;
}

static __forceinline unsigned LastPosition(tagNCOLTUPRGN *range)
{
    while (range->next)
        range = range->next;
    return range->end;
}
static __forceinline tagSYM *FindExtra(tagSYM *list, tagSYM *reg)
{
    for (; list; list = list->nextExtra)
        if (list == reg)
            break;
    return list;
}

// Decides what happens to `region` and returns what is left of the value's lifetime behind it. In this order: remove
// instructions that keep a register busy; fold the region away when defining the value again at its uses is cheaper than
// a register; without a free register, fold the uses, the loads or the memory home in, or free a register by force; with
// one that is free over a part only, split the region there; last, build the region's loads and compare the costs again.
// @ 0x10068680 forced frame align on; speed off; cse L113#9 off; slot _first$1 -24; slot _last$1 -20; counts entry=91194000 fill @7=91194000 @8=0 L14#1=9000/91185000 L36#1=65418000/25776000 L57#1=84657000/6537000 L67#1=1200000/5337000 L76#1=87738000/5000 L77#1=4700/300 L86#1=3800/100 L14#2=1485000/89709000 @31=89600000 @32=45000 L19#1=300000/60000 L36#2=4000/25772000 L36#3=2118000/23654000 L36#4=200/23653000 @79=300000 @80=23285000 L41#1=23085000/0 L117#1=1981000/85762000 L58#2=5674000/0 L133#1=5000/87743000 L135#1=1296000/86447000 L150#1=1981000/85762000 L159#1=1456000/86287000 L183#1=87597000/0 L150#2=377000/85385000 L150#3=5000/85385000 L159#2=5000/86287000 L159#3=83929000/2358000 L159#4=2131000/227000 L161#1=0/192000 @377=175000 @378=316000 @383=142000 @384=30000 L176#1=20000/146000 L121#1=210000/1771000 @29=45000 @30=255000 L139#1=5000/89967000 L140#1=1000000/87743000 L82#2=500/2500 L82#4=1900/100 L92#1=3300/500 L103#1=3000/0 L105#1=1/0 L113#1=500/2500 L113#2=200/2300 L113#3=100/2200 L159#8=27000/41000
tagNCOLREGION *NColProcessCandidateRegion(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagNCOLREGION *rest,
                                          tagNCOLUSEBENEFITS *benefits, Tuple *def, int countLife)
{
    tagSYM *sym = life->sym;
    tagSYM *extras;                                 // registers that removing an instruction would free
    tagBV *useable;
    {
        tagSYM *list;
        unsigned splitAt;
        useable = NColDeterminePhysregUseable(region, sym, &list, &splitAt);
        while (!useable->head) {
            SbvFree(useable);
            rest = NColSplitRegion(region, splitAt);
            useable = NColDeterminePhysregUseable(region, sym, &list, &splitAt);
        }
        if (!rest && !life->regions) {
            AllocatorState *state = &tls_0.state;
            __assume(state != 0);                   // keeps the address in a register (docs/codegen.md)
            for (ExtraAvail *e = state->extraAvail; e; e = e->next) {
                tagSYM *reg = e->reg;
                if (SbvTestBit(useable, reg->index) && !FindExtra(list, reg)) {
                    unsigned position = e->instr->position;
                    reg->nextExtra = list;
                    reg->extraPosition = position;
                    list = reg;
                }
            }
        }
        extras = list;
    }

    unsigned first = region->ranges->start;
    unsigned last = LastPosition(region->ranges);
    int foldable = 0;
    unsigned depth = 0;
    int defCount = 0;
    int benefit;
    if (benefits && region->uses && !(life->flags & 8) && !NColRecalcUsesExtraReg(life, 0)) {
        if (tls_0.state.forSpeed)
            depth = tls_0.state.loopDepth[life->defs->position];
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
            ++defCount;
        if (!defCount)
            defCount = 1;
        benefit = NColBenefitOfUsesInRange(benefits, first, last, &foldable, countLife ? life : 0);
    } else {
        benefit = 0;
    }

    int cost;
    int window;                                     // the register is free over the whole region
    tagSYM *reg;
    {
        int whole;
        reg = NColDeterminePhysregAvail(life, region, useable, first, last, extras, &whole, &cost);
        region->margin = 0x7fffffff;
        window = whole;
    }
    if (foldable) {
        if (window && !tls_0.state.forSpeed) {
            if (FindExtra(extras, reg))
                benefit += tls_0.state.tupleAt[reg->extraPosition]->opcode == 0x13b ? 2 : 0;
            if (reg->index == 0x31) {
                for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next)
                    benefit += NColMdSpecialRegBenefit(tls_0.state.tupleAt[u->position], sym);
            }
        }
        int again = (MdmDefCost(def) << (depth * 2)) * defCount;
        if (again >= benefit) {
            SbvFree(useable);
            NColFoldAwayRegion(region, life, def);
            return rest;
        }
        benefit -= again;
        region->margin = benefit;
    }
    int madeAvail;
    if (!reg) {
        if (foldable) {
            NColFoldAwayRegion(region, life, def);
            SbvFree(useable);
            return rest;
        }
        if (tls_0.state.optimize && !FWvmSafe && !(life->flags & 8) && NColTryFoldUses(region, life)) {
            SbvFree(useable);
            return rest;
        }
        if (NColSourceOfLoadCanBeFolded(region, life)) {
            NColBuildRegionLoads(life, region, 0, 0);
            NColDoLoadFold(region, life);
            life->flags |= 4;
            return rest;
        }
        if (NColCanReplaceWithMem(region, sym, life->field_24, life->field_30)) {
            NColBuildRegionLoads(life, region, 0, 0);
            NColDoReplaceWithMem(region, sym, life);
            life->flags |= 4;
            SbvFree(useable);
            return rest;
        }
        unsigned start = region->start;
        unsigned block = tls_0.state.blockOf[start];           // in a variable of its own: it decides the registers of the whole function
        unsigned end = NColLastAppearInBlock(region, block);
        reg = NColTryToImproveAllocation(life, region, useable, start, end, &cost, 1);
        if (!reg)
            reg = NColTryToImproveAllocation(life, region, useable, start, start, &cost, 1);
        if (!reg) {
            reg = NColMakePhysregAvail(sym, region, useable);
            cost = 1;
            madeAvail = 1;
        } else {
            madeAvail = 0;
        }
        tagNCOLTUPRGN *range = region->ranges;
        window = !range->next && range->start == tls_0.state.window->start && range->end == tls_0.state.window->end;
    } else {
        madeAvail = 0;
    }
    if (window) {
        region->first = first;
        region->last = last;
    } else {
        if (!foldable) {
            unsigned to, from;
            if (NColIsLousyCoverage(region, cost, &from, &to, first, last)) {
                tagSYM *better = NColTryToImproveAllocation(life, region, useable, from, to, &cost, 0);
                if (better)
                    reg = better;
            }
        }
        rest = NColSeparateProcessedRegion(life, region, rest, cost);
        region->first = region->ranges->start;
        region->last = LastPosition(region->ranges);
    }
    if (useable->head) {                            // give the set back: its nodes to the pool's list, then the set
        int pool = useable->pool;
        if (tls_0.state.firstNode[pool])
            tls_0.state.lastNode[pool]->next = useable->head;
        else
            tls_0.state.firstNode[pool] = useable->head;
        for (tagSBV *node = useable->head; node; node = node->next) {
            if (!node->next) {
                tls_0.state.lastNode[pool] = node;
                break;
            }
        }
        useable->head = 0;
    }
    ReturnVector(useable);

    int reused;
    if (window && !life->regions && !rest) {
        reused = 1;
        region->loads = life->loads;
        life->flags |= 0x20;
    } else {
        reused = 0;
        NColBuildRegionLoads(life, region, reg, rest);
    }
    if (tls_0.state.optimize && !FWvmSafe && !reused && foldable &&
        (NColDefContainsNoMem(def) || !tls_0.state.forSpeed || (region->uses && !region->uses->next))) {
        int loads = 0, defs = 0;
        if (tls_0.state.forSpeed) {
            for (NColLoad *l = region->loads; l; l = l->next)
                loads += 1 << (tls_0.state.loopDepth[l->position] * 2);
            for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
                defs += 1 << (tls_0.state.loopDepth[d->position] * 2);
        } else {
            for (NColLoad *l = region->loads; l; l = l->next)
                ++loads;
            for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
                ++defs;
        }
        int total = 0;
        for (tagNCOLTUPRGN *r = region->ranges; r; r = r->next)
            total += NColBenefitOfUsesInRange(benefits, r->start, r->end, &foldable, 0);
        int again = MdmDefCost(def) * (loads + defs);
        if (again >= total) {
            region->loads = 0;
            NColFoldAwayRegion(region, life, def);
            return rest;
        }
        region->margin = total - again;
    }
    if (madeAvail)
        region->flags |= 0x20;
    region->reg = reg;
    return rest;
}
