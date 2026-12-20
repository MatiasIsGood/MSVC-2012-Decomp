// Whether a load of a spilled candidate can be replaced by computing its value again: the instruction that defined it
// is repeated at the load, so everything it reads has to be in the same register there as at the definition.
#include <string.h>
#include "tuple.h"

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    unsigned short type;                            // the register's type; its low 12 bits are the size
    char pad_2[0xa];
    SymHome *home;                                  // 0xc
};
struct tagBV;
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;                                     // 0x8: the definition it reloads
    int field_c;
    unsigned block;                                 // 0x10: for a load at a block's start, the block
    unsigned position;                              // 0x14
    unsigned defPosition;                           // 0x18
    unsigned char flags;                            // 0x1c
};
enum {
    LOAD_AT_BLOCK = 1,                              // at the start of a block (tls_f648[block].firstPosition)
    LOAD_2 = 2,
    LOAD_8 = 8,
    LOAD_10 = 0x10,
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x10];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    int field_1c;
    tagNCOLLOAD *loads;                             // 0x20
    char pad_24[0x14];
    unsigned char flags;                            // 0x38
};
enum { REGION_FLAG_2 = 2 };
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8: none when the candidate has no register anywhere
    char pad_c[0x14];
    tagBV *field_20;                                // 0x20: positions tested by SbvTestBit
    tagBV *field_24;                                // 0x24
    char pad_28[0x24];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
enum { LIFE_FLAG_2 = 2, LOAD_FLAG_4 = 4 };
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};
struct FuncInfo {
    char pad_0[0xe4];
    unsigned flags;                                 // 0xe4
};
enum { FUNC_HAS_EH = 0x800000, FUNC_HAS_SEH = 0x4000000 };
enum { OP_114 = 0x114, KIND_MEM = 2, KIND_5 = 5, KIND_6 = 6 };

extern __declspec(thread) tagNCOLLIFETIME *tls_f640; // one per candidate
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) FuncInfo *tls_dccc;
extern __declspec(thread) tagREGION *tls_113f8;
extern __declspec(thread) int tls_dd08;             // optimise for speed
extern __declspec(thread) unsigned *tls_f674;       // the loop depth at a position

tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
int NColInSpillRange(tagSYM *, unsigned);
int NColCanExtendAlreadyProcessed(unsigned, tagNCOLLIFETIME *, Tuple *, tagNCOLLIFETIME *);
int NColHasLoadAtPoint(tagNCOLLIFETIME *, unsigned);
tagREGION *MscGetNearestEnclosingTryRegion(Tuple *, tagREGION *);
int NColMdIsFoldableDef(Tuple *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);
void NColFoldAwayRegion(tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);
unsigned char SbvTestBit(tagBV *, unsigned long);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);

#define CANDIDATE(sym) (&tls_f640[(sym)->home->candidate])
// The register has the operand's size.
#define SAME_SIZE(op, reg) (!(((op)->type.bits ^ (reg)->type) & 0xfff))

// life: the spilled candidate; load: the load to replace; def: the position of the definition to repeat.
// @ 0x100c7640 open 74% layout: whole body; the original tests the two exception flags one at a time and places the try-region check and the defsTracked case out of line (a replayed profile, counts entry=1000 fill, brings it to 626 bytes against 648)
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned def)
{
    int defsTracked = 0;
    if (!(load->flags & (LOAD_AT_BLOCK | LOAD_8))) {
        Tuple *at = tls_f654[load->position];
        if (at->flags & TUPLE_IS_INSTR) {
            Tuple *dst = at->dst;
            if (dst && dst->kind == KIND_REG && !dst->reg && (CANDIDATE(dst->sym)->flags & LIFE_FLAG_2))
                defsTracked = 1;
        }
    }
    Tuple *t = tls_f654[def];
    if ((tls_dccc->flags & FUNC_HAS_SEH) || (tls_dccc->flags & FUNC_HAS_EH)) {
        // with exception handling the load and the definition have to be in the same try region
        if (t->opcode != OP_114) {
            Tuple *src = t->src;
            if (src) {
                unsigned char kind = src->kind;
                if (kind == KIND_MEM || kind == KIND_5 || kind == KIND_6) {
                    tagREGION *region = MscGetNearestEnclosingTryRegion(t, tls_113f8);
                    if (region && MscGetNearestEnclosingTryRegion(tls_f654[load->position], tls_113f8) != region)
                        return 0;
                }
            }
        }
    }
    unsigned position = load->position;
    for (Tuple *src = t->src; src; src = src->next) {
        if (src->kind != KIND_REG)
            continue;
        if (defsTracked)
            return 0;
        tagNCOLLIFETIME *candidate = CANDIDATE(src->sym);
        if (!candidate->regions) {
            if (load->flags & (LOAD_AT_BLOCK | LOAD_2 | LOAD_8 | LOAD_10))
                return 0;
            continue;
        }
        if (load->flags & LOAD_AT_BLOCK) {
            tagSYM *reg = NColGetPhysregAssignedAtAppear(position, candidate);
            if (!reg || !SAME_SIZE(src, reg))
                return 0;
            unsigned start = tls_f648[load->block].firstPosition;
            if (NColGetPhysregAssignedAtAppear(start, candidate) != reg)
                return 0;
            if (NColInSpillRange(reg, position) || NColInSpillRange(reg, start))
                return 0;
            continue;
        }
        if (load->flags & LOAD_8)
            return 0;
        if ((load->flags & LOAD_2) && NColHasLoadAtPoint(candidate, position))
            return 0;
        tagSYM *reg = NColGetPhysregAssignedAtAppear(position, candidate);
        if (reg) {
            if (!SAME_SIZE(src, reg) || NColInSpillRange(reg, position))
                return 0;
        } else if (!NColCanExtendAlreadyProcessed(position, candidate, src, life)) {
            return 0;
        }
    }
    return 1;
}

// The weight of a point: 1 << its loop depth.
#define WEIGHT(position) (1u << tls_f674[position])

// For each region of a spilled candidate with one definition: repeat the definition at every use instead of loading
// the value, when every use can take it (NColLoadCanBeRecalcd) and the uses weigh no more than the loads they replace.
// @ 0x100ca6f0 open 87% layout: whole body; the original has the 8-aligned frame (and esp, -8, frame align on), puts the size-mode count and the noFold test in its cold area, and enters the loop at its test
void NColFoldRecalcs(tagNCOLLIFETIME *life)
{
    tagNCOLLOAD load;
    memset(&load, 0, sizeof load);
    tagSYM *sym = life->sym;
    tagBV *noFold = life->field_24;
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        if (!region->field_1c)
            continue;
        unsigned def;
        Tuple *defTuple;
        if (!region->defs) {
            // no definition in the region: every load reloads the same one
            if (!(region->flags & REGION_FLAG_2))
                continue;
            tagNCOLLOAD *first = region->loads;
            if (!(first->flags & LOAD_FLAG_4))
                continue;
            def = first->defPosition;
            tagNCOLLOAD *l = first->next;
            while (l && (l->flags & LOAD_FLAG_4) && l->defPosition == def)
                l = l->next;
            if (l)
                continue;
            defTuple = first->def;
            if (!NColMdIsFoldableDef(defTuple))
                continue;
        } else {
            if (region->defs->next)
                continue;
            def = region->defs->position;
            if (region->loads || SbvTestBit(life->field_20, def))
                continue;
            defTuple = tls_f654[def];
            if (!NColMdIsFoldableDef(defTuple) || !NColCanRecalc(life, def))
                continue;
        }
        tagNCOLTUPNUMLIST *use;
        for (use = region->uses; use; use = use->next) {
            unsigned position = use->position;
            if (noFold && SbvTestBit(noFold, position))
                break;
            if (NColMdNoFoldBenefit(tls_f654[position], defTuple, sym, 0) == 0x7fffffff)
                break;
            load.position = position;
            if (!NColLoadCanBeRecalcd(life, &load, def))
                break;
        }
        if (use)
            continue;
        // what the loads cost against what computing again at every use costs: by count when optimising for size,
        // weighted by loop depth for speed
        unsigned loads = 0, uses = 0;
        if (tls_dd08) {
            if (region->defs)
                loads = WEIGHT(def);
            else
                for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                    loads += WEIGHT(l->position);
            for (use = region->uses; use; use = use->next)
                uses += WEIGHT(use->position);
        } else {
            if (region->defs)
                loads = 1;
            else
                for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                    loads++;
            for (use = region->uses; use; use = use->next)
                uses++;
        }
        if (uses > loads)
            continue;
        for (tagNCOLLOAD *l = region->loads; l; l = l->next)
            if (!(l->flags & (LOAD_AT_BLOCK | LOAD_2 | LOAD_8)))
                NColRemoveDummyComponentUses(tls_f654[l->position], defTuple, l->position);
        NColFoldAwayRegion(region, life, defTuple);
        region->loads = 0;
        region->field_1c = 0;
    }
}
