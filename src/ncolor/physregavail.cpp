// Which physical registers a region may use, and which of them is free over the whole region.
#include "tuple.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const unsigned long RegAttrib[];             // bit 0: the callee saves it
extern int FWvmSafe;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

// A candidate or a physical register. Registers that share bits hang on one chain from the widest of them.
struct tagSYM {
    TupleType type;                                 // the low 12 bits: its size
    char pad_4[8];
    tagSYM *widest;                                 // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[8];
    tagSYM *nextPreferred;                          // 0x34
    char pad_38[0xc];
    tagBV *avoid;                                   // 0x44, registers that make a longer encoding
    char pad_48[0x1c];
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
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad_8[0x30];
    tagSYM *window;                                 // 0x38, the register this lifetime has a window of its own on
};

struct tagREGION {
    int field_0;
    unsigned kind;                                  // 0x4
};
struct Function {
    char pad_0[0x80];
    int field_80;                                   // differs from field_84 when the frame is aligned at run time
    int field_84;
    char pad_88[0x5c];
    unsigned flags;                                 // 0xe4
};
enum { NUM_REGS = 364 };

extern __declspec(thread) Function *tls_dccc;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) unsigned *tls_f650;       // the number of the block a tuple is in
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
// The same table, reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
struct AllocatorState {
    char pad_0[0xf64c];
    Tuple **tuples;                                 // 0xf654 of the thread's block
};
extern __declspec(thread) AllocatorState tls_8;
static __forceinline Tuple *TupleAt(unsigned position)
{
    AllocatorState *state = &tls_8;
    __assume(state != 0);
    return state->tuples[position];
}
extern __declspec(thread) tagNCOLTUPRGN **tls_f65c; // for each block and register, the free range to start at
extern __declspec(thread) unsigned tls_f690;        // the number of blocks
extern __declspec(thread) tagNCOLTUPRGN **tls_f6a0; // for each register, the windows others would like it in
extern __declspec(thread) tagSYM *tls_113f4;        // the physical registers

tagBV *NColMdGetInitialRegisters(TupleType);
void NColMdAddToPreferences(Tuple *, Tuple *, tagBV *);
int NColMdIsCopyInstr(Tuple *);
Tuple *NColMdLeaPref(Tuple *);
tagSYM *NColAddToPreferences(Tuple *, unsigned, tagBV *, tagSYM *, int);
tagREGION *RgnFindContainingFunclet(tagREGION *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
const unsigned long *NColMdGetRegOrder(tagSYM *);
tagSYM *NColBestCoverage(tagNCOLLIFETIME *, tagNCOLREGION *, tagBV *, unsigned, unsigned, int *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);
int NColDetermineCovered(tagNCOLTUPRGN *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, tagSYM *);
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);
int NColIsNoLoadDef(tagNCOLLIFETIME *, unsigned);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);

static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->widest == b->widest && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// r13 holds the aligned frame in a funclet, so it is not free there in any of its widths.
static __forceinline void TrimUseable(tagBV *useable, Tuple *t)
{
    Function *f = tls_dccc;
    if (f->field_84 == f->field_80)
        return;
    if (!(f->flags & 0x80000)) {
        unsigned kind = RgnFindContainingFunclet((tagREGION *)t->block)->kind;
        if (kind != 5 && kind != 6 && kind != 7 && kind != 8)
            return;
    }
    SbvClrBit(useable, tls_113f4[14].index);
    SbvClrBit(useable, tls_113f4[30].index);
    SbvClrBit(useable, tls_113f4[46].index);
    SbvClrBit(useable, tls_113f4[62].index);
}
void NColMdTrimUseableRegisters(tagBV *, Tuple *, Tuple *);

// The registers of the candidate's class that every definition and use of the region allows, and a list of those it
// would best get, so that a copy at its ends goes away. *conflict: the position that leaves no register.
// @ 0x10068d50 open 90% regalloc: the whole body; the first loop of the original reads the tuple table through the state pointer; registers and block order are the profile's
tagBV *NColDeterminePhysregUseable(tagNCOLREGION *region, tagSYM *sym, tagSYM **preferred, unsigned *conflict)
{
    tagSYM *prefs = 0;
    tagBV *useable = NColMdGetInitialRegisters(sym->type);
    unsigned last = 0;
    Tuple *opr;
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        unsigned position = def->position;
        Tuple *t = tls_f654[position];
        if (position == last) {
            // The same instruction again: its next operand for the candidate.
            do
                opr = opr->next;
            while (opr->kind != KIND_REG || opr->sym->widest != sym);
        } else {
            opr = Tuple::FindDstSym(t, sym);
        }
        NColMdTrimUseableRegisters(useable, t, opr);
        if (!useable->head) {
            *conflict = position;
            return useable;
        }
        NColMdAddToPreferences(opr, t, useable);
        last = position;
    }

    last = 0;
    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        Tuple *t = tls_f654[position];
        if (position == last) {
            do
                opr = opr->next;
            while (opr->kind != KIND_REG || opr->sym->widest != sym);
        } else {
            for (opr = t->src; opr; opr = opr->next)
                if (((1 << opr->kind) & 6) && Overlap(opr->sym, sym))
                    break;
        }
        if (opr->ud_link) {
            Tuple *user = tls_f654[(unsigned)opr->ud_link];
            NColMdTrimUseableRegisters(useable, user, opr);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, user, useable);
        } else {
            TrimUseable(useable, t);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, t, useable);
        }
        last = position;
    }

    if (last) {
        Tuple *t = tls_f654[last];
        int copy = NColMdIsCopyInstr(t);
        if (copy || (t->opcode == 0x114 && (t->src->opcode == 0x4fe || t->src->opcode == 0x501)))
            prefs = NColAddToPreferences(t->dst, last, useable, 0, !copy);
    }
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        Tuple *t = tls_f654[def->position];
        if (NColMdIsCopyInstr(t)) {
            prefs = NColAddToPreferences(t->src, def->position, useable, prefs, 0);
        } else {
            Tuple *lea = t->opcode == 0x114 ? NColMdLeaPref(t) : 0;
            if (lea)
                prefs = NColAddToPreferences(lea, def->position, useable, prefs, 1);
        }
    }
    *preferred = prefs;
    return useable;
}

static __forceinline tagSBV *FindChunk(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63;
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= base) {
            if (node->firstBit == base)
                return node;
            return 0;
        }
    }
    return 0;
}
static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = FindChunk(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline int CanUseAtStart(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!Tuple::FindSrcSym(t, life->sym) && NColIsNoLoadDef(life, position))
        return 1;
    if (NColPhysregInOprList(t->src, position, reg))
        return 0;
    return 1;
}
static __forceinline int CanUseAtEnd(unsigned position, tagSYM *reg, tagNCOLLIFETIME *life)
{
    Tuple *t = TupleAt(position);
    if (!(t->flags & TUPLE_IS_INSTR))
        return 1;
    if (!NColPhysregInOprList(t->dst, position, reg))
        return 1;
    if (Tuple::FindDstSym(t, life->sym))
        return 0;
    return 1;
}

// Whether each of the ranges lies within one of the register's free ranges.
// life: 0 when the instructions at the ends do not matter.
static __forceinline int Covered(tagNCOLTUPRGN *range, tagNCOLTUPRGN *avail, tagNCOLLIFETIME *life, tagSYM *reg)
{
    for (; range; range = range->next) {
        unsigned start = range->start;
        unsigned end = range->end;
        for (;; avail = avail->next) {
            if (avail->start > end)
                return 0;
            if (avail->start >= start || (start >= avail->start && start <= avail->end))
                break;
        }
        for (; avail->start <= end; avail = avail->next) {
            unsigned from = avail->start;
            // Two tests, not one ||: the lower bound is checked before avail->end is loaded.
            if (start < from)
                return 0;
            unsigned to = avail->end;
            if (end > to)
                return 0;
            if (start == from && life && !CanUseAtStart(from, reg, life))
                return 0;
            if (to == end && life && !CanUseAtEnd(to, reg, life))
                return 0;
            if (to >= end)
                break;
        }
    }
    return 1;
}

// @ 0x1018f620 forced 0,27,28,30,31,1,2,3,4,5,25,7,8,9,10,11,12,13,15,16,23,26,6,17,18,19,20,21,22,14,29,24; frame align pad
int NColDetermineCovered(tagNCOLTUPRGN *range, tagNCOLTUPRGN *avail, tagNCOLLIFETIME *life, tagSYM *reg)
{
    return Covered(range, avail, life, reg);
}

// The first free range of a register that overlaps [first, last].
static __forceinline tagNCOLTUPRGN *FirstOverlapping(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tls_f650[first];
    unsigned row = block * NUM_REGS + reg->index;
    tagNCOLTUPRGN *avail = tls_f65c[row];
    for (++block; block < tls_f690; ++block) {
        row += NUM_REGS;
        tagNCOLTUPRGN *later = tls_f65c[row];
        if (later && first <= later->end) {
            if (first > (later->end + avail->start) / 2) {
                // Nearer from behind.
                tagNCOLTUPRGN *found = 0;
                for (; later && later->end >= first; later = later->prev)
                    if (later->start <= last)
                        found = later;
                return found;
            }
            break;
        }
    }
    for (; avail; avail = avail->next) {
        if (avail->start > last)
            return 0;
        if (avail->end >= first)
            return avail;
    }
    return 0;
}
static __forceinline int CalleeSaves(tagSYM *reg)
{
    return RegAttrib[MscGetCorrespondingXMMRegister(reg, 0)->index] & 1;
}

// The register for a region that spans [first, last]: a preferred one when it is free, else the first free one in the
// order of its class; one that came free only just before goes behind the others.
// @ 0x10069570 open 92% regalloc: the whole body; the original reloads the block table and the number of blocks in each turn of the search for the first free range, and its frame is 4 bytes larger
tagSYM *NColDeterminePhysregAvail(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *useable, unsigned first,
                                  unsigned last, tagSYM *preferred, int *covered, int *pieces)
{
    tagNCOLTUPRGN *ranges = region->ranges;
    unsigned tried = 0;
    unsigned triedToo = 0;
    *covered = 0;
    for (tagSYM *reg = preferred; reg; reg = reg->nextPreferred) {
        if (life->sym->avoid && SbvTestBit(life->sym->avoid, reg->index))
            continue;
        if (!tried)
            tried = reg->index;
        else
            triedToo = reg->index;
        tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, first, last);
        if (avail && NColDetermineCovered(ranges, avail, life, reg)) {
            *covered = 1;
            return reg;
        }
    }
    if (life->sym->avoid) {
        for (tagSYM *reg = preferred; reg; reg = reg->nextPreferred) {
            if (!SbvTestBit(life->sym->avoid, reg->index))
                continue;
            if (!tried)
                tried = reg->index;
            else
                triedToo = reg->index;
            tagNCOLTUPRGN *avail = NColFindFirstOverlappingAvailRegion(reg, first, last);
            if (avail && NColDetermineCovered(ranges, avail, life, reg)) {
                *covered = 1;
                return reg;
            }
        }
    }

    tagSYM *lastChoice = 0;                         // saved by the callee and wanted by another, or ymm6 to ymm15
    tagSYM *wanted = 0;                             // another candidate would like it
    tagSYM *recent = 0;                             // came free only just before
    unsigned recentGap = ~0u;
    const unsigned long *order = NColMdGetRegOrder(life->sym);
    unsigned number;
    for (int i = 0; (number = order[i]) != 0; ++i) {
        if (!TestBit(useable, number))
            continue;
        if (number == tried || number == triedToo)
            continue;
        tagSYM *reg = &tls_113f4[number];
        tagNCOLTUPRGN *avail = FirstOverlapping(reg, first, last);
        if (!avail || !Covered(ranges, avail, life, reg))
            continue;
        *covered = 1;
        if (reg->index >= 0x76 && reg->index <= 0x7f) {
            if (!lastChoice)
                lastChoice = reg;
            continue;
        }
        if (tls_dcf4 && !FWvmSafe && reg->widest != life->window) {
            unsigned start = ranges->start;
            unsigned end = ranges->end;
            tagNCOLTUPRGN *window;
            for (window = tls_f6a0[reg->widest->index]; window; window = window->next) {
                if (window->start > end) {
                    window = 0;
                    break;
                }
                if (start < window->end && window->start < end)
                    break;
            }
            if (window) {
                if (CalleeSaves(reg)) {
                    if (!lastChoice)
                        lastChoice = reg;
                } else if (!wanted) {
                    wanted = reg;
                }
                continue;
            }
        }
        int isInteger = (1 << reg->type.BaseType()) & 0x1e;
        if (CalleeSaves(reg))
            return recent ? recent : reg;
        unsigned gap = first - avail->start;
        if (gap >= (isInteger ? 1u : 3u))
            return reg;
        if (recentGap == ~0u || gap > recentGap) {
            recent = reg;
            recentGap = gap;
        }
    }
    if (recent)
        return recent;
    if (wanted)
        return wanted;
    if (lastChoice)
        return lastChoice;
    return NColBestCoverage(life, region, useable, first, last, pieces);
}
