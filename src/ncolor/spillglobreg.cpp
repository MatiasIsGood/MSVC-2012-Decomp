// build: ltcg
// Putting a global register back into memory over the part of the function it was given.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(field_28)
CHECKED_READ(flags)

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagSYM {
    int field_0;
    tagSYM *value;                                  // 0x4, what the register holds
    char pad_8[0x24];
    tagBLOCK *firstBlock;                           // 0x2c
    tagBLOCK *lastBlock;                            // 0x30
};
enum { KIND_6 = 6, OP_ENTER = 0x518, OP_EXIT = 0x519 };

void LoLegalize(Tuple *);
Tuple *CmdInsertExit(tagSYM *, tagSYM *, Tuple *);
void NColSpillGlobregInInstr(tagFUNC *, Tuple *, tagSYM *, Tuple *);
void NColAddGlobregLoadStores(tagFUNC *, Tuple *, tagSYM *, Tuple *);

static __forceinline int IsReg(Tuple *o, tagSYM *reg) { return o->kind == KIND_REG && o->reg == reg; }

// `alone`: no later instruction reads the register before it is written again, so this one works on memory directly.
// Otherwise the register stays, with a load in front of the instruction or a store behind it.
static __forceinline void SpillInstr(tagFUNC *func, Tuple *t, tagSYM *reg, Tuple *home, int alone)
{
    if (alone) {
        NColSpillGlobregInInstr(func, t, reg, home);
        LoLegalize(t);
    } else {
        NColAddGlobregLoadStores(func, t, reg, home);
    }
}

// Walks the instructions from the first to the end of the last block the register was given. `pending` is the
// first instruction of a run that uses it: it is rewritten at the next definition, at a label, at the register's own
// load, and at the end, when it is known whether anything else in the run read the register. Returns 0 when something
// did, so that the register is still needed for part of the way.
// @ 0x10186460 open 86% regalloc: the original has the double-aligned frame (and esp, -8). With frame:align=on, the block order and reg _src$1 ecx forced, all that is left is that it keeps the constants 0 and 1 for inLastBlock and result in eax (xor eax, eax / mov / inc eax / mov) where ours stores them as immediates, and which of two endings shares the reload of dst
int NColSpillGlobreg(tagFUNC *func, tagSYM *reg)
{
    if (!reg->firstBlock)
        return 0;
    tagBLOCK *lastBlock = reg->lastBlock;
    Tuple *t = reg->firstBlock->first;
    int inLastBlock = 0;
    int result = 1;
    int alone = 0;
    Tuple *pending = 0;
    Tuple *home = 0;
    for (;;) {
        Tuple *next = t->next;
        if (Read_flags(t) & TUPLE_IS_INSTR) {
            if (t->opcode == OP_EXIT) {
                if (t->src->reg == reg)
                    Tuple::Remove(t, 0);
            } else if (t->opcode == OP_ENTER) {
                if (t->dst->reg == reg) {
                    if (t->src->kind == KIND_6)
                        home = Tuple::Copy(t->src, 0);
                    Tuple::Remove(t, 0);
                    if (pending) {
                        SpillInstr(func, pending, reg, home, alone);
                        pending = 0;
                    }
                }
            } else {
                for (Tuple *src = t->src; src; src = src->next) {
                    if (IsReg(src, reg)) {
                        alone = 0;
                        if (!pending) {
                            pending = t;
                            alone = 1;
                        } else {
                            result = 0;
                        }
                    }
                }
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (IsReg(dst, reg)) {
                        if (!pending) {
                            alone = 1;
                            pending = t;
                        } else if (pending != t) {
                            if (dst->sym != reg->value) {
                                alone = 0;
                                result = 0;
                                CmdInsertExit(reg->value, reg, t);
                            } else {
                                if (alone) {
                                    NColSpillGlobregInInstr(func, pending, reg, home);
                                    LoLegalize(pending);
                                } else {
                                    NColAddGlobregLoadStores(func, pending, reg, home);
                                    alone = 1;
                                }
                                pending = t;
                            }
                        }
                    }
                }
            }
        } else if (t->kind == KIND_LABEL) {
            if (pending) {
                SpillInstr(func, pending, reg, home, alone);
                pending = 0;
            }
        } else if (t->kind == KIND_BLOCK && Read_field_28(t)) {
            if (inLastBlock)
                break;
            if ((tagBLOCK *)Read_field_28(t) == lastBlock)
                inLastBlock = 1;
        }
        t = next;
    }
    if (pending)
        SpillInstr(func, pending, reg, home, alone);
    return result;
}

// Here for the link to see that the second argument is not read (the original's call does not set it); the function
// itself is in tuple/list_edits.cpp.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}
