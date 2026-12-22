// build: /Ob2
// Collect the uses and definitions of an instruction range, including
// wrapped symbols and the optional set of indirect definition numbers.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagPAS;
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;
};
struct tagBV {
    tagBV *nextFree;
    signed char pool;
};
struct tagASMINFO {
    unsigned field_0;
    tagPAS *defs;
    tagPAS *uses;
    tagBV *numbers;
};
enum tagMEMPOOL { AsmPool = 8 };
extern const unsigned long SymExtractOpcode[];
void AdjustAsmInfoForCall(Tuple *, tagASMINFO *);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void ProcessOprGoingGlobal(Tuple *, tagBV *);

// @ 0x101919b0 open 95% layout: label chain matching and the definition loop have different cold placement
void BuildTupleListPointsAtSets(Tuple *start, Tuple *end, tagBV *bv, int defs, int uses,
                               tagASMINFO *info, bool collectNumbers)
{
    int stopAtLabel = end && end->kind == KIND_LABEL;
    for (Tuple *t = start; t != end; t = t->next) {
        if (stopAtLabel) {
            unsigned char kind = t->kind;
            // Keep the label test separate from the later instruction flag load.
            _ReadWriteBarrier();
            if (kind == KIND_LABEL) {
                Tuple *label = t->dst;
                while (label && label != end)
                    label = label->next;
                if (label == end)
                    return;
            }
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (uses) {
            for (Tuple *src = t->src; src; src = src->next) {
                tagSYM *sym;
                unsigned char kind = src->kind;
                if (kind < 2)
                    continue;
                if (kind <= 3)
                    sym = src->sym;
                else {
                    if (kind <= 4)
                        continue;
                    // Preserve the two comparisons around the indirect kinds.
                    _ReadWriteBarrier();
                    if (kind > 6)
                        continue;
                    sym = src->indirectSym;
                }
                if (!sym || sym->kind == 3)
                    continue;
                info->uses = AddToPas(info->uses, sym->base, 0);
                if (bv) {
                    Tuple *op = Tuple::MakeSym(SymExtractOpcode[sym->kind], src->type, sym);
                    ProcessOprGoingGlobal(op, bv);
                }
            }
        }
        if (defs) {
            if (t->kind == 0xe)
                AdjustAsmInfoForCall(t, info);
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                tagSYM *sym;
                switch (dst->kind) {
                case 2:
                    sym = dst->sym;
                    break;
                case 6:
                    sym = dst->indirectSym;
                    if (collectNumbers && dst->field_28) {
                        if (!info->numbers) {
                            tagBV *set = BvAllocPbv(AsmPool);
                            set->pool = AsmPool;
                            info->numbers = set;
                        }
                        SbvSetBit(info->numbers, dst->field_28);
                    }
                    break;
                default:
                    continue;
                }
                if (sym && sym->kind != 3)
                    info->defs = AddToPas(info->defs, sym->base, 0);
            }
        }
    }
}
