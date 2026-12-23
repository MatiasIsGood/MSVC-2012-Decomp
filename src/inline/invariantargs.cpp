// InlInvariantArgs (inline.obj): is every argument of a call that sits in a loop the same on each iteration?
// The symbols the arguments read are collected (a fifth one gives up), then every instruction of the loop is checked for
// a store to them, or for a change to memory when an argument is read through a pointer.
// Two more members of Tuple, declared here through the name of a third. In tuple.h they would renumber the temporaries
// of every file that includes it, and forced markers name those (NColSubsumption's `reg t642#1 ebx` stopped proving).
#define QuerySideEffect(arg) \
    QuerySideEffect(arg); \
    static int QueryCallSideEffect(Tuple *call); \
    static Tuple *FindMemRef(Tuple *t, Tuple *use, Tuple **found)
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(info)

#undef QuerySideEffect
#include "bottomup.h"

struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// A symbol as this function reads it.
struct InlSym {
    char field_0[8];
    unsigned char kind;                              // 0x8
    InlSym *base;                                    // 0xc   the symbol this one is a part of
    char field_10[8];
    Tuple *definition;                               // 0x18  set when the operand is a single-definition value
    char field_1c[8];
    long size;                                       // 0x24
    long offset;                                     // 0x28
};

struct InlFuncInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;                    // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned : 15;
    unsigned hasSummary : 1;                         // 0x3b bit 15
    char field_3f[0x19];
    InlFuncInfo *info;                               // 0x58
};
#pragma pack(pop)

// The loop, and the chain from a block tuple to it.
struct tagBLOCK {
    tagBLOCK *next;                                  // 0x0
    char field_4[0x18];
    Tuple *first;                                    // 0x1c
    Tuple *end;                                      // 0x20
};

struct InlLoop {
    char field_0[0x14];
    tagBLOCK *header;                                // 0x14
    tagBLOCK *latch;                                 // 0x18
};

struct InlNest {
    char field_0[0xac];
    InlLoop *loop;                                   // 0xac
};

static __forceinline InlSym *symOf(Tuple *t)
{
    return (InlSym *)t->sym;
}

// A register or variable operand (kind 1 or 2) with one definition.
// The mask is kept in a local and returned by value: it gives the original's `and eax, 6`.
static __forceinline int isValueOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool isDefinedValue(Tuple *t)
{
    return isValueOperand(t) && symOf(t)->definition;
}

static __forceinline int hasSummary(tagSYMBOL *s)
{
    unsigned present = s->hasSummary;
    __assume(present <= 1);
    return present;
}

// The instructions that pass one argument.
static __forceinline bool isArgumentPass(Tuple *t)
{
    return t->opcode == 0x50d || t->opcode == 0x524;
}

// @ 0x10192070 open 95% regalloc: c2 keeps the callee, the argument and the loop tuple in other registers and slots (same frame); the profile block order and cold piece are not reproduced
int __fastcall InlInvariantArgs(Tuple *call)
{
    InlSym *syms[5];
    int count = 0;
    int depth = 0;
    int memoryChanges = 0;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    int argNumber = 0;

    for (Tuple *a = call->src; a; a = a->next) {
        if (!isDefinedValue(a))
            continue;
        Tuple *pass = symOf(a)->definition;
        if (!isArgumentPass(pass))
            continue;
        Tuple *value = pass->src;
        if (Read_kind(value) == 6)
            return 0;
        // A value computed by a call has to be a call without side effects whose own arguments are invariant.
        if (isDefinedValue(value)) {
            if (Read_kind(symOf(value)->definition) != 0xe
                || Tuple::QueryCallSideEffect(symOf(value)->definition)
                || !InlInvariantArgs(symOf(value)->definition))
                return 0;
        }
        // An address the callee may write through: it must not also be read through.
        if (Read_kind(value) == 3) {
            if (!callee || !Read_info(callee)->bottomUp.get_ipKillDerefParamsBv()
                || SbvTestBit(Read_info(callee)->bottomUp.get_ipKillDerefParamsBv(), argNumber)) {
                if (symOf(value)->kind == 7)
                    return 0;
                if (!Read_info(callee)->bottomUp.get_ipRefDerefParamsBv()
                    || SbvTestBit(Read_info(callee)->bottomUp.get_ipRefDerefParamsBv(), argNumber))
                    return 0;
            }
        }
        if (Read_kind(value) == 2
            || (Read_kind(value) == 3
                && (!callee || !Read_info(callee)->bottomUp.get_ipRefDerefParamsBv()
                    || SbvTestBit(Read_info(callee)->bottomUp.get_ipRefDerefParamsBv(), argNumber)))) {
            if (symOf(value)->kind == 7)
                return 0;
            syms[count++] = symOf(value);
            if (count >= 5)
                return 0;
        }
        ++argNumber;
    }
    if (!count)
        return 1;

    // Walk back to the start of the block the call is in, outside any region opened before it.
    Tuple *start;
    for (start = call; start; start = start->prev) {
        if (Read_kind(start) == KIND_BLOCK && !depth)
            break;
        if (start->opcode == 0x5a3)
            ++depth;
        else if (start->opcode == 0x5a4)
            --depth;
    }

    InlLoop *loop = ((InlNest *)start->field_28)->loop;
    for (tagBLOCK *block = loop->header; block != loop->latch->next; block = block->next) {
        for (Tuple *t = block->first->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;

            // Uses of the addresses that were collected.
            if (!memoryChanges) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if (Read_kind(s) != 3)
                        continue;
                    for (int i = 0; i < count; ++i) {
                        if (syms[i]->base != symOf(s)->base)
                            continue;
                        Tuple *use = 0;
                        Tuple *x = t;
                        while (x->dst && isDefinedValue(x->dst)) {
                            x = Tuple::FindUse(x, &use);
                            if (Read_kind(x) == 0xe)
                                break;
                            if (use->operandFlags & 0x80) {
                                Tuple *mem;
                                Tuple::FindMemRef(x, use, &mem);
                                if (mem == x->dst)
                                    return 0;
                                break;
                            }
                        }
                        if (Read_kind(x) == 0xe || (x->dst && (!use || !(use->operandFlags & 0x80))))
                            memoryChanges = 1;
                        break;
                    }
                }
            }

            // A call in the loop that may change what an address argument points to.
            if (Read_kind(t) == 0xe) {
                int number = 0;
                tagSYMBOL *other = Tuple::GetCallFeSym(t);
                for (Tuple *a = t->src; a; a = a->next) {
                    if (!isDefinedValue(a) || !isArgumentPass(symOf(a)->definition))
                        continue;
                    if (!other || !hasSummary(other) || !Read_info(other)->bottomUp.get_ipKillDerefParamsBv()
                        || SbvTestBit(Read_info(other)->bottomUp.get_ipKillDerefParamsBv(), number)) {
                        Tuple *value = symOf(a)->definition->src;
                        if (Read_kind(value) == 3) {
                            for (int i = 0; i < count; ++i)
                                if (symOf(value)->base == syms[i]->base)
                                    return 0;
                        } else if (memoryChanges) {
                            return 0;
                        }
                    }
                    ++number;
                }
            }

            // Stores to the collected variables.
            for (Tuple *d = t->dst; d; d = d->next) {
                if (!isDefinedValue(d) && Read_kind(d) == 2 && symOf(d)->kind != 7) {
                    InlSym *sym = symOf(d);
                    for (int i = 0; i < count; ++i) {
                        if (syms[i]->base != sym->base)
                            continue;
                        if (syms[i] == sym
                            || (syms[i]->offset < sym->size + sym->offset
                                && sym->offset < syms[i]->size + syms[i]->offset))
                            return 0;
                    }
                }
                if (Read_kind(d) == 6 && memoryChanges)
                    return 0;
            }
        }
    }
    return 1;
}
