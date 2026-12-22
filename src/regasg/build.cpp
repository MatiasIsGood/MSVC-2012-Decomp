// build: ltcg /Ob1
// Building the interference graph for the old allocator.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(dst)

enum tagMEMPOOL { Temp = 9 };
enum { RegCount = 0x160, LastUse = 0x4000 };
struct tagBV {
    void *head;
    unsigned char pool;
};
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 remaining;
};
struct tagFBVNEXTPOS {
    void *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)

struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base, *nextAlias;
    char pad_14[4];
    int field_18;
    char pad_1c[4];
    unsigned long number;
    int size, offset;
    char pad_2c[8];
    tagSYM *preferred;
    char pad_38[4];
    int field_3c;
    char pad_40[0x24];
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0x20];
    tagBV *liveOut;
};
struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;
};
struct RegState {
    char pad_0[0xdcb0];
    unsigned currentLine;
    char pad_dcb4[8];
    unsigned relativeLine;
    char pad_dcc0[0x10e74 - 0xdcc0];
    tagBV *conflicts[RegCount];
    tagSYM *physical;
};
__declspec(thread) RegState tls_0;
extern unsigned RegAttrib[];

tagBV *BvAllocPbv(tagMEMPOOL);
void BvFreePbv(tagBV *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
void SbvCopy(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
Tuple *RegFindInDstList(tagSYM *, Tuple *);
Tuple *RegFindInSrcList(tagSYM *, Tuple *);
int RegUsedAgain(Tuple *);

// As in peeps/storedst.cpp, the link drops the unused second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

static __forceinline void setLine(tagFUNC *func, Tuple *t)
{
    tls_0.relativeLine = t->line;
    if (t->line)
        tls_0.currentLine = func->baseLine + t->line;
}

static __forceinline bool tracked(tagSYM *s)
{
    return s->kind == 3 && s->field_18;
}

static __forceinline bool excluded(unsigned long reg)
{
    return (RegAttrib[reg] & 2) != 0;
}

static __forceinline void addConflicts(unsigned long reg, tagBV *live)
{
    SbvOr(tls_0.conflicts[reg], live);
    tls_0.physical[reg].flags |= 0x10;
}

static __forceinline void byteOperand(Tuple *operand)
{
    if (((unsigned short)operand->type.bits & 0xfff) == 1) {
        SbvSetBit(tls_0.conflicts[7], operand->reg->number);
        SbvSetBit(tls_0.conflicts[8], operand->reg->number);
        SbvSetBit(tls_0.conflicts[6], operand->reg->number);
        operand->reg->flags |= 0x80;
    }
}

static __forceinline void byteSymbol(tagSYM *s)
{
    SbvSetBit(tls_0.conflicts[7], s->number);
    SbvSetBit(tls_0.conflicts[8], s->number);
    SbvSetBit(tls_0.conflicts[6], s->number);
    s->flags |= 0x80;
}

// @ 0x101e3040 open 96% regalloc: the line update reuses the first load of t->line and the TLS base spills differently
void __fastcall RegBuildConflict(tagFUNC *func)
{
    tagBV *physical = FbvCreate(Temp, RegCount);
    tagBV *live = BvAllocPbv(Temp);
    live->pool = Temp;
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        setLine(func, t);

        for (Tuple *u = t->src; u; u = u->next) {
            if (Read_kind(u) != KIND_REG || !tracked(u->sym))
                continue;
            tagSYM *sym = u->reg;
            if (Read_kind(sym) == 1) {
                unsigned long reg = sym->base->number;
                if (reg < RegCount) {
                    FbvClrBit(physical, reg);
                    u->operandFlags |= LastUse;
                }
            } else {
                if (!RegFindInDstList(sym, t)) {
                    SbvClrBit(live, sym->number);
                    if (MscIsTupCopy(t, 0) && Read_kind(Read_dst(t)) == KIND_REG &&
                        Read_dst(t)->reg->kind == 1 && !(u->operandFlags & 0x80) &&
                        !excluded(Read_dst(t)->reg->base->base->number))
                        sym->preferred = Read_dst(t)->reg->base;
                }
                byteOperand(u);
            }
        }

        for (Tuple *d = Read_dst(t); d; d = d->next) {
            if (Read_kind(d) == KIND_REG) {
                if (tracked(d->sym)) {
                    tagSYM *sym = d->reg;
                    if (Read_kind(sym) == 1) {
                        unsigned long reg = sym->base->number;
                        if (!excluded(reg)) {
                            FbvSetBit(physical, reg);
                            addConflicts(reg, live);
                        }
                    } else {
                        unsigned long n = sym->number;
                        if (!SbvTestBit(live, n)) {
                            SbvSetBit(live, n);
                            if (MscIsTupCopy(t, 0) && t->src->kind == KIND_REG &&
                                t->src->reg->kind == 1 && !excluded(t->src->reg->base->base->number))
                                sym->preferred = t->src->reg->base;
                            else
                                sym->preferred = 0;
                        }
                        tagFBVNEXTPOS pos;
                        for (unsigned long r = FbvNextEx(physical, &pos); r != ~0UL; r = FbvNextEx(0, &pos))
                            SbvSetBit(tls_0.conflicts[r], n);
                        byteOperand(d);
                    }
                } else if (d->sym->kind == 1) {
                    unsigned long reg = d->reg->base->number;
                    if (!excluded(reg))
                        addConflicts(reg, live);
                }
            } else if (Read_kind(d) == 10) {
                tagSBVNEXTPOS pos;
                for (unsigned long r = SbvNextEx((tagBV *)d->field_24, &pos); r != ~0UL; r = SbvNextEx(0, &pos))
                    if (!excluded(r))
                        addConflicts(r, live);
            }
        }
    }
    SbvFree(live);
    BvFreePbv(physical);
}

static __forceinline void usePhysical(Tuple *u, unsigned long r, tagBV *physical, tagBV *live)
{
    if (!SbvTestBit(physical, r) && !RegUsedAgain(u)) {
        SbvOr(tls_0.conflicts[r], live);
        SbvSetBit(physical, r);
        u->operandFlags |= LastUse;
    } else {
        u->operandFlags &= ~LastUse;
    }
}

// @ 0x101e3400 open 88% frame: the original keeps the stack aligned while walking the two sparse sets
void __fastcall RegBuildGlobalConflict(tagFUNC *func)
{
    tagBV *physical = BvAllocPbv(Temp);
    physical->pool = Temp;
    tagBV *live = BvAllocPbv(Temp);
    live->pool = Temp;

    // Seed the physical set from each block's live-out set, then walk back to the block marker.
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        SbvCopy(physical, block->liveOut);
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            setLine(func, t);

            for (Tuple *d = t->dst; d; d = d->next) {
                if (d->kind == KIND_REG) {
                    if (tracked(d->sym)) {
                        tagSYM *sym = d->reg;
                        if (sym->kind == 1) {
                            sym->base->field_3c = 0x1000000;
                            if (!RegFindInSrcList(sym, t)) {
                                unsigned long r = sym->base->number;
                                if (!excluded(r)) {
                                    SbvClrBit(physical, r);
                                    tls_0.physical[r].flags |= 0x10;
                                }
                            }
                        } else {
                            if (((unsigned short)d->type.bits & 0xfff) == 1)
                                byteSymbol(sym);
                            if (!RegFindInSrcList(sym, t)) {
                                SbvClrBit(live, sym->number);
                                if (MscIsTupCopy(t, 0) && t->src->kind == KIND_REG &&
                                    t->src->reg->kind == 1 && t->src->type.IsCompatibleWith(d->type) &&
                                    !excluded(t->src->reg->base->base->number))
                                    sym->preferred = t->src->reg->base;
                            }
                        }
                    } else if (d->sym->kind == 1) {
                        unsigned long r = d->reg->base->number;
                        if (!excluded(r)) {
                            addConflicts(r, live);
                            d->reg->base->field_3c = 0x1000000;
                        }
                        // Kill only aliases fully covered by this write, unless the instruction also reads it.
                        if (!Tuple::FindSrcRegInterf(t, &tls_0.physical[r])) {
                            tagSYM *reg = d->reg;
                            for (tagSYM *alias = reg->base; alias; alias = alias->nextAlias) {
                                if (reg->offset <= alias->offset &&
                                    reg->size + reg->offset >= alias->size + alias->offset)
                                    SbvClrBit(physical, alias->number);
                            }
                        }
                    } else if (d->type.BaseType() != 5) {
                        unsigned long r = d->reg->base->number;
                        SbvClrBit(physical, r);
                        tls_0.physical[r].flags |= 0x10;
                    }
                } else if (d->kind == 10) {
                    tagSBVNEXTPOS pos;
                    for (unsigned long r = SbvNextEx((tagBV *)d->field_24, &pos); r != ~0UL; r = SbvNextEx(0, &pos)) {
                        if (!excluded(r)) {
                            addConflicts(r, live);
                            tls_0.physical[r].field_3c = 0x1000000;
                            SbvClrBit(physical, r);
                        }
                    }
                }
            }

            for (Tuple *u = t->src; u; u = u->next) {
                if (u->kind != KIND_REG)
                    continue;
                if (tracked(u->sym)) {
                    tagSYM *sym = u->reg;
                    if (sym->kind == 1) {
                        unsigned long r = sym->base->number;
                        if (excluded(r))
                            continue;
                        usePhysical(u, r, physical, live);
                    } else {
                        if (((unsigned short)u->type.bits & 0xfff) == 1)
                            byteSymbol(sym);
                        unsigned long n = sym->number;
                        if (SbvTestBit(live, n) || RegUsedAgain(u)) {
                            u->operandFlags &= ~LastUse;
                            continue;
                        }
                        u->operandFlags |= LastUse;
                        SbvSetBit(live, n);
                        if (physical->head) {
                            tagSBVNEXTPOS pos;
                            for (unsigned long r = SbvNextEx(physical, &pos); r != ~0UL; r = SbvNextEx(0, &pos))
                                SbvSetBit(tls_0.conflicts[r], n);
                        }
                        if (MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
                            t->dst->reg->kind == 1 && !(u->operandFlags & 0x80) &&
                            t->dst->type.IsCompatibleWith(u->type) && !excluded(t->dst->reg->base->base->number))
                            sym->preferred = t->dst->reg->base;
                        else
                            sym->preferred = 0;
                    }
                } else if (u->sym->kind == 1) {
                    unsigned long r = u->reg->number;
                    if (!excluded(r))
                        SbvSetBit(physical, r);
                } else if (u->type.BaseType() != 5) {
                    unsigned long r = u->reg->base->number;
                    usePhysical(u, r, physical, live);
                }
            }
        }
    }
    SbvFree(live);
    SbvFree(physical);
}
