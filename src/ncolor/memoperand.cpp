// Keeping a candidate in memory instead of a register: what it costs, and whether it may be done.
#include "tuple.h"
#include <string.h>
#pragma intrinsic(memset)

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    char pad_0[0xc];
    SymHome *home;                                  // 0xc
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[4];
    unsigned char alignment;                        // 0x30
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned position;                              // 0x14
    char pad_18[8];
};
struct tagNCOLLIFETIME {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    char pad_18[8];
    tagBV *storedAt;                                // 0x20, the positions where a definition also goes to memory
    char pad_24[0xc];
    Tuple *memory;                                  // 0x30, the operand it lives in
    char pad_34[0x28];
};
struct tagNCOLUSEBENEFITS {
    tagNCOLUSEBENEFITS *next;
    unsigned position;                              // 0x4
    int benefit;                                    // 0x8
};
enum { KIND_MEM = 2, KIND_6 = 6, NEVER = 0x7fffffff };

__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
static __forceinline int IsMemKind(Tuple *o) { return o->get_kind() == KIND_MEM || o->get_kind() == KIND_6; }
static __forceinline int IsCandidate(Tuple *o, tagSYM *s) { return o->get_kind() == KIND_REG && o->sym == s; }
extern __declspec(thread) int tls_dd08;             // optimising for speed
extern __declspec(thread) tagNCOLLIFETIME *tls_f640; // one per candidate
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) unsigned *tls_f674;       // the loop depth at a position

unsigned char SbvTestBit(tagBV *, unsigned long);
int ItfKilledInRange(Tuple *, Tuple *, Tuple *);
int ItfPartialInterf(Tuple *, Tuple *);
int CmpLeafs(Tuple *, Tuple *);
int MscIsTupCopy(Tuple *, int);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColMdCanReplaceCandWithMemWithAlignment(Tuple *, tagSYM *, unsigned long);

// What the uses in [first, last] gain from a register; *possible is 0 when one of them cannot do without.
// @ 0x100c7580 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,16,15,10~; frame align pad
int NColBenefitOfUsesInRange(tagNCOLUSEBENEFITS *use, unsigned first, unsigned last, int *possible,
                             tagNCOLLIFETIME *life)
{
    tagNCOLLOAD load;
    if (life)
        memset(&load, 0, sizeof(load));
    // The caller supplies a separate status flag. A local qualifier lets the speed load pass the store.
    int *__restrict out = possible;
    *out = 1;
    int total = 0;
    int speed = tls_dd08;
    for (; use; use = use->next) {
        unsigned position = use->position;
        if (position < first)
            continue;
        if (position > last)
            break;
        int benefit = use->benefit;
        if (benefit == NEVER) {
            *out = 0;
            return NEVER;
        }
        if (speed)
            benefit <<= 2 * tls_f674[position];
        total += benefit;
        if (life) {
            load.position = position;
            if (!NColLoadCanBeRecalcd(life, &load, life->defs->position)) {
                *out = 0;
                return NEVER;
            }
        }
    }
    return total;
}

// @ 0x100cab20 open 92% regalloc: position is stored on the stack where the original reads use->position again, and sym is not copied to edi for the second loop; block order
int NColCanReplaceWithMem(tagNCOLREGION *region, tagSYM *sym, tagBV *excluded, Tuple *memory)
{
    int alignment;
    if (!memory)
        alignment = sym->alignment;
    else
        alignment = memory->kind == KIND_MEM ? memory->sym->alignment : (unsigned char)memory->field_3c;
    tagNCOLTUPNUMLIST *def = region->defs;
    if (def) {
        Tuple **tuples = tls_f654;
        do {
            if (!NColMdCanReplaceCandWithMemWithAlignment(tuples[def->position], sym, alignment))
                return 0;
            def = def->next;
        } while (def);
    }
    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        if (excluded && SbvTestBit(excluded, position))
            return 0;
        if (!NColMdCanReplaceCandWithMemWithAlignment(tls_f654[position], sym, alignment))
            return 0;
    }
    return 1;
}

// Whether something writes the memory operand while the candidate is live. A copy of `stored` into it does not count.
// @ 0x100dd150 open 94% regalloc: memory is in ebx from the start in the original; get_kind is known to keep ecx there, so t->dst is not read again; block order
int NColMemOprModifiedInLife(Tuple *memory, tagNCOLLIFETIME *life, tagSYM *stored)
{
    if (memory->kind != KIND_MEM) {
        tagNCOLTUPRGN *range = life->ranges;
        if (range) {
            Tuple **tuples = tls_f654;
            do {
                if (ItfKilledInRange(tuples[range->start], tuples[range->end], memory))
                    return 1;
                range = range->next;
            } while (range);
        }
        return 0;
    }
    tagSYM *sym = memory->sym;
    SymHome *home = sym->home;
    for (tagNCOLTUPRGN *range = life->ranges; range; range = range->next) {
        unsigned position = range->start;
        Tuple *end = tls_f654[range->end + 1];
        for (Tuple *t = tls_f654[range->start]; t != end; t = t->next, ++position) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (!ItfPartialInterf(memory, dst)) {
                    if (dst->kind != KIND_REG || dst->reg)
                        continue;
                    // Another candidate: it is written to its own place in memory where its bit is set.
                    tagNCOLLIFETIME *other = &tls_f640[dst->sym->home->candidate];
                    if (!other->memory)
                        continue;
                    tagSYM *otherSym = other->memory->sym;
                    if (otherSym->home != home)
                        continue;
                    if (otherSym != sym
                        && (otherSym->offset >= sym->size + sym->offset || sym->offset >= otherSym->size + otherSym->offset))
                        continue;
                    if (other->storedAt && SbvTestBit(other->storedAt, position))
                        return 1;
                } else {
                    if (stored && MscIsTupCopy(t, 0) && t->src->get_kind() == KIND_REG
                        && IsMemKind(t->dst) && !CmpLeafs(t->dst, memory)
                        && IsCandidate(t->src, stored))
                        continue;
                    return 1;
                }
            }
        }
    }
    return 0;
}
