// build: /O2 /Oy-
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union {
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);

#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[20];
    unsigned flags;
    Tuple *marker, *end;
    char field_24[12];
    tagBV *field_30, *field_34;
    tagBV *savedIn, *savedOut;
    tagBV *candidateIn, *candidateOut;
    tagBV *liveIn, *liveOut;
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[60];
    int lineBase;
};

struct tagPAS { tagPAS *next; tagSYM *sym; };
tagPAS *ItfGetPas(unsigned);
struct tagGRINFO {
    unsigned long id;
    tagBV *aliases;
    int useCount, field_c;
    Tuple *firstUse;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *equiv, *nextEquiv;
    char field_14[12];
    unsigned long number;
    long size, offset;
    tagBLOCK *firstBlock, *lastBlock;
    int field_34;
    union { tagGRINFO *regInfo; tagPAS *members; };
    tagSYM *parent;
    char field_40[8];
    int position;
};

struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct ThreadBlock {
    char field_0[8];
    ThreadState state;
    char field_684[0xdcb0 - 8 - sizeof(ThreadState)];
    int absoluteLine;
    char field_dcb4[8];
    int line;
    char field_dcc0[0xdf34 - 0xdcc0];
    tagSYM noreg;
    char field_df80[0xdf9c - 0xdf34 - sizeof(tagSYM)];
    tagSYM **candidates;
};
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline void setLine(tagFUNC *func, Tuple *instr)
{
    tls_0.line = instr->line;
    if (instr->line)
        tls_0.absoluteLine = instr->line + func->lineBase;
}

enum tagMEMPOOL { RegisterPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void GrgAirlockEnterloads(tagFUNC *, tagBLOCK *, int);
void UndoRegCandidate(tagFUNC *, tagSYM *, Tuple *);
Tuple *CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
void ExtractSubreg(Tuple *, tagBV *, tagBV *);
int ItfPasDirection(Tuple *, Tuple *);

static __forceinline tagBV *newSet()
{
    tagBV *set = BvAllocPbv(RegisterPool);
    set->pool = RegisterPool;
    return set;
}

static __forceinline bool contains(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    tagSBV *p = set->head;
    while (p && p->firstBit < base)
        p = p->next;
    return p && p->firstBit == base && (p->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline void clearBit(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->firstBit >= base) {
            if (p->firstBit == base) {
                p->bits &= BIT_clear_masks[bit & 63];
                if (!p->bits)
                    SbvFreeNode(set, p);
            }
            break;
        }
    }
}

static __forceinline void setBit(tagBV *set, unsigned long bit)
{
    tagSBV **link = &set->head;
    unsigned long base = bit & ~63UL;
    tagSBV *p;
    while ((p = *link) && p->firstBit < base)
        link = &p->next;
    if (!p || p->firstBit != base) {
        p = SbvAlloc(set);
        p->firstBit = base;
        p->next = *link;
        *link = p;
    }
    p->bits |= BIT_masks[bit & 63];
}

// Subtract the aliases in ascending word order, recycling each emptied node.
static __forceinline void subtract(tagBV *set, tagBV *aliases)
{
    tagSBV *a = set->head;
    tagSBV *b = aliases->head;
    while (a && b) {
        if (a->firstBit < b->firstBit) {
            a = a->next;
        } else if (a->firstBit > b->firstBit) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *dead = a;
                a = a->next;
                SbvFreeNode(set, dead);
            } else {
                a = a->next;
            }
        }
    }
}

static __forceinline void killAliases(tagBV *set, unsigned index)
{
    tagPAS *p = ItfGetPas(index);
    // Group entries expand to their member lists before the outer scan resumes.
    tagPAS *group = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            group = p;
            p = sym->members;
            if (!p) {
                p = group->next;
                continue;
            }
            sym = p->sym;
        }
        if (sym->regInfo && sym->regInfo->aliases)
            subtract(set, sym->regInfo->aliases);
        p = p->next;
        if (!p && group) {
            p = group->next;
            group = 0;
        }
    }
}

static __forceinline void killOverlaps(tagBV *available, tagSYM *sym)
{
    // Invalidate on any overlap. The backward pass checks full coverage.
    if (sym->equiv->nextEquiv) {
        for (tagSYM *p = sym->equiv; p; p = p->nextEquiv) {
            if (p != sym && sym->offset < p->offset + p->size && p->offset < sym->offset + sym->size &&
                p->regInfo && p->regInfo->id)
                SbvClrBit(available, p->regInfo->id);
        }
    }
}

// @ 0x100cd7a0 open 88% frame: padding, and the opcode and operand scans have different spills. With frame align pad the first difference shifts from +3 to +8
void Enterloads(tagFUNC *func)
{
    // A pending definition can be undone if it is overwritten or dies at
    // the block boundary. Available tracks which registers already hold a value.
    tagBV *pending = newSet();
    tagBV *available = newSet();
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        GrgAirlockEnterloads(func, block, 0);
        SbvCopy(available, block->liveIn);
        Tuple *t;
        for (t = block->marker->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            setLine(func, t);
            if (t->kind == 0x14 || t->opcode == 0x548 || t->opcode == 0x54a) {
                unsigned opcode = t->opcode;
                // Test the excluded opcode range before the sparse switch, as in Enterloads.
                if (opcode >= 0x57e || opcode < 0x577) {
                    switch (opcode) {
                    case 0x548: case 0x56f: case 0x571: case 0x573: case 0x575:
                    case 0x576: case 0x57e: case 0x586: case 0x587: case 0x589:
                        SbvFreeList(available);
                        break;
                    }
                }
            }

            tagSYM *placeholder = &tls_0.noreg;
            for (Tuple *op = t->src; op; op = op->next) {
                if (op->kind != KIND_REG || op->reg != placeholder)
                    continue;
                tagSYM *sym = op->sym;
                if (sym->parent)
                    sym = sym->parent;
                unsigned long id = sym->regInfo->id;
                if (contains(available, id)) {
                    clearBit(pending, id);
                    continue;
                }
                if (SbvTestBit(pending, id)) {
                    UndoRegCandidate(func, sym, t);
                    setLine(func, t);
                } else {
                    SbvSetBit(pending, id);
                }
                SbvClrBit(pending, sym->regInfo->id);
                SbvSetBit(available, sym->regInfo->id);
                Tuple *enter = CmdInsertEnter(sym, placeholder, t);
                ExtractSubreg(enter, available, pending);
                sym->regInfo->firstUse = enter;
            }

            for (Tuple *op = t->dst; op; op = op->next) {
                tagSYM *sym = 0;
                unsigned index = 0;
                switch (op->kind) {
                case KIND_REG: {
                    if (op->reg != placeholder)
                        continue;
                    sym = op->sym;
                    if (sym->parent)
                        sym = sym->parent;
                    unsigned long id = sym->regInfo->id;
                    if (contains(pending, id)) {
                        UndoRegCandidate(func, sym, t);
                        setLine(func, t);
                    } else if (!(op->operandFlags & 15)) {
                        setBit(pending, id);
                    }
                    setBit(available, sym->regInfo->id);
                    sym->regInfo->firstUse = t;
                    if (t->opcode == 0x518)
                        continue;
                    ++sym->regInfo->useCount;
                    break;
                }
                case 2:
                    sym = op->sym;
                    if (sym->regInfo && sym->regInfo->id)
                        SbvClrBit(available, sym->regInfo->id);
                    break;
                case 6:
                    index = op->field_28;
                    break;
                case KIND_PAS:
                    index = op->field_24;
                    if (ItfPasDirection(t, op) == -1)
                        continue;
                    break;
                default:
                    continue;
                }
                if (!sym)
                    killAliases(available, index);
                else
                    killOverlaps(available, sym);
            }
        }

        SbvMinus(pending, block->liveOut);
        if (pending->head) {
            for (unsigned long i = SbvNext(pending); i != ~0UL; i = SbvNext(0))
                UndoRegCandidate(func, tls_0.candidates[i], 0);
            SbvFreeList(pending);
            t = t->prev;
            while (!(t->flags & TUPLE_IS_INSTR) && t->kind != KIND_BLOCK)
                t = t->prev;
            setLine(func, t);
        }
        block->candidateIn = 0;
        block->candidateOut = 0;
    }
    SbvFree(pending);
    SbvFree(available);
}
