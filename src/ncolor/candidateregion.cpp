// build: ltcg /Oy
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
struct BvFreeLists {
    tagSBV *first[47];                              // 0x450
    tagSBV *last[47];                               // 0x50c
    tagBV *vectors[47];                             // 0x5c8
};
// Part of the thread's block that the code addresses from its start at offset 8.
struct AllocatorState {
    char pad_0[0xf6d4];
    ExtraAvail *extraAvail;                         // 0xf6dc of the thread's block
};
struct Window { unsigned start, end; };
struct tagNCOLUSEBENEFITS;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) BvFreeLists tls_450;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;             // optimising for speed
extern __declspec(thread) unsigned *tls_f650;       // the number of the block a tuple is in
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) Window *tls_f668;         // the window NColMakePhysregAvail or the search for a gap has freed
extern __declspec(thread) unsigned *tls_f674;       // the loop depth at a position
extern __declspec(thread) AllocatorState tls_8;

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
static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}
static __forceinline void ReturnVector(tagBV *bv)
{
    int pool = bv->pool;
    bv->nextFree = tls_450.vectors[pool];
    tls_450.vectors[pool] = bv;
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

// The local cost is addressed at the aligned stack offset +0x20 in the original.
// With /Oy its alignment also restores the esp-relative frame throughout the body.
// @ 0x10068680 open 91% frame: the frame is now aligned but reserves 0x50 rather than 0x44 bytes, and block placement still differs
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
            AllocatorState *state = &tls_8;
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
        if (tls_dd08)
            depth = tls_f674[life->defs->position];
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
            ++defCount;
        if (!defCount)
            defCount = 1;
        benefit = NColBenefitOfUsesInRange(benefits, first, last, &foldable, countLife ? life : 0);
    } else {
        benefit = 0;
    }

    __declspec(align(8)) int cost;
    int window;                                     // the register is free over the whole region
    tagSYM *reg;
    {
        int whole;
        reg = NColDeterminePhysregAvail(life, region, useable, first, last, extras, &whole, &cost);
        region->margin = 0x7fffffff;
        window = whole;
    }
    if (foldable) {
        if (window && !tls_dd08) {
            if (FindExtra(extras, reg))
                benefit += tls_f654[reg->extraPosition]->opcode == 0x13b ? 2 : 0;
            if (reg->index == 0x31) {
                for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next)
                    benefit += NColMdSpecialRegBenefit(tls_f654[u->position], sym);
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
        if (tls_dcf4 && !FWvmSafe && !(life->flags & 8) && NColTryFoldUses(region, life)) {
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
        unsigned block = tls_f650[start];           // in a variable of its own: it decides the registers of the whole function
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
        window = !range->next && range->start == tls_f668->start && range->end == tls_f668->end;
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
    ReturnList(useable);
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
    if (tls_dcf4 && !FWvmSafe && !reused && foldable &&
        (NColDefContainsNoMem(def) || !tls_dd08 || (region->uses && !region->uses->next))) {
        int defs = 0, loads = 0;
        if (tls_dd08) {
            for (NColLoad *l = region->loads; l; l = l->next)
                loads += 1 << (tls_f674[l->position] * 2);
            for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next)
                defs += 1 << (tls_f674[d->position] * 2);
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
