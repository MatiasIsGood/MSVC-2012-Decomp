// Whether a load of a spilled candidate can be replaced by computing its value again: the instruction that defined it
// is repeated at the load, so everything it reads has to be in the same register there as at the definition.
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
struct tagNCOLLOAD {
    char pad_0[0x10];
    unsigned block;                                 // 0x10: for a load at a block's start, the block
    unsigned position;                              // 0x14
    char pad_18[4];
    unsigned char flags;                            // 0x1c
};
enum {
    LOAD_AT_BLOCK = 1,                              // at the start of a block (tls_f648[block].firstPosition)
    LOAD_2 = 2,
    LOAD_8 = 8,
    LOAD_10 = 0x10,
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    void *regions;                                  // 0x8: none when the candidate has no register anywhere
    char pad_c[0x40];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
enum { LIFE_FLAG_2 = 2 };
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

tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
int NColInSpillRange(tagSYM *, unsigned);
int NColCanExtendAlreadyProcessed(unsigned, tagNCOLLIFETIME *, Tuple *, tagNCOLLIFETIME *);
int NColHasLoadAtPoint(tagNCOLLIFETIME *, unsigned);
tagREGION *MscGetNearestEnclosingTryRegion(Tuple *, tagREGION *);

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
