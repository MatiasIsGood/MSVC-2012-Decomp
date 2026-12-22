// Block-level split-point insertion in the old register allocator.
#include "coloring.h"

struct SplitSym {
    int field_0;
    SplitSym *variable;
    unsigned char volatile kind;                        // 0x08
    unsigned char flags;                                // 0x09
    unsigned char marks;                                // 0x0a
    unsigned char field_b;                              // 0x0b
    SplitSym *base;                                     // 0x0c
    int priority;                                       // 0x10
    SplitSym *volatile phys;                            // 0x14
    SplitSym *nextList;                                 // 0x18
    SplitSym *prevList;                                 // 0x1c
    unsigned long regno;                                // 0x20
};

struct SplitTuple {
    int field_0;
    SplitTuple *next;                                   // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned flags2;                                    // 0x1c
    int field_20;                                       // 0x20
    union {
        SplitSym *sym;                                  // 0x24
        tagBV *killed;                                  // 0x24
    };
    SplitSym *reg;                                      // 0x28
    int field_2c;                                       // 0x2c
    SplitTuple *src;                                    // 0x30
    SplitTuple *dst;                                    // 0x34
};

struct SplitBlock {
    SplitBlock *next;                                   // 0x00
    int field_4;                                        // 0x04
    tagBLOCKLIST *preds;                                // 0x08
    char pad_c[0xc];                                    // 0x0c..0x17
    unsigned flags;                                     // 0x18
    SplitTuple *first;                                  // 0x1c
    SplitTuple *last;                                   // 0x20
    char pad_24[0x1c];                                  // 0x24..0x3f
    tagBV *physIn;                                      // 0x40
};

Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg);

static __forceinline bool IsReg(SplitTuple *op)
{
    unsigned char k = op->kind;
    return k == 1 || k == 1;
}

// @ 0x101b6ad0 forced reg t541 eax; reg t542 eax; reg t546 eax; reg t549 eax; reg _u$1#2 ecx
void __fastcall BlockSplits(tagBLOCK *block, tagSYM *sym, tagBV *bv)
{
    SplitBlock *b = (SplitBlock *)block;
    SplitSym *target = (SplitSym *)sym;
    tagBV *phys = SbvCreateFrom(b->physIn);
    tagBV *avail = SbvCreateFrom(bv);
    SbvMinus(avail, phys);

    for (SplitTuple *t = b->first; t != b->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode != 0x519) {
            for (SplitTuple *u = t->src; u; u = u->next) {
                if (IsReg(u) && u->reg == target) {
                    if (!avail->head) {
                        SbvCopy(avail, bv);
                        SbvMinus(avail, phys);
                        ColMakeSplitPointOne(t->prev, target->regno);
                        b->flags |= 0x40000;
                    }
                    break;
                }
            }
        }
        for (SplitTuple *u = t->src; u; u = u->next) {
            if (IsReg(u)) {
                SplitSym *reg = u->reg;
                if (reg->kind == 2) {
                    if (reg->phys && (u->flags2 & 0x4000) && !(u->flags2 & 0x200))
                        SbvClrBit(phys, reg->phys->regno);
                } else if (reg->kind == 1) {
                    if (u->sym->kind == 3) {
                        if ((u->flags2 & 0x4000) && !(u->flags2 & 0x200))
                            SbvClrBit(phys, reg->base->regno);
                    } else {
                        SbvClrBit(avail, reg->base->regno);
                    }
                }
            }
        }
        for (SplitTuple *u = t->dst; u; u = u->next) {
            if (u->kind == 1) {
                SplitSym *reg = u->reg;
                if (reg->kind == 2) {
                    if (reg->phys) {
                        SbvClrBit(avail, reg->phys->regno);
                        SbvSetBit(phys, u->reg->phys->regno);
                    }
                } else if (reg->kind == 1) {
                    SbvClrBit(avail, reg->base->regno);
                    if (u->sym->kind == 3)
                        SbvSetBit(phys, u->reg->base->regno);
                }
            } else if (u->kind == 0xa) {
                SbvMinus(avail, u->killed);
            }
        }
        if (t->opcode != 0x518) {
            for (SplitTuple *u = t->dst; u; u = u->next) {
                if (u->kind == 1 && u->reg == target) {
                    if (!(u->flags2 & 0xf)) {
                        SbvCopy(avail, bv);
                        SbvMinus(avail, phys);
                    }
                    break;
                }
            }
        }
    }

    SbvFree(phys);
    SbvFree(avail);
}
