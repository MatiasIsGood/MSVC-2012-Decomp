// build: ltcg
// Splitting live ranges in the old register allocator. Scan instructions backward to
// find pressure peaks, then put additional splits on control-flow boundaries.
enum GLOBREGLASS_ENUM { GLOBREGLASS_I, GLOBREGLASS_F };
enum tagMEMPOOL { MEMPOOL_9 = 9 };
class Tuple;
struct tagBV { void *head; unsigned char pool; };
struct tagBLOCK;
struct tagFUNC {
    char pad[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next;
    int field_4;
    tagBLOCK *block;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *pred, *succ;
    char pad_10[8];
    unsigned flags;                               // 0x18
    Tuple *first, *last;
    char pad_24[0x14];
    int group;                                    // 0x38
    union { int visited; tagBLOCK *workNext; };    // 0x3c
    char pad_40[4];
    tagBV *physOut;                               // 0x44
    tagBV *liveIn;                                // 0x48
    tagBV *liveOut;                               // 0x4c
    tagBV *live;                                  // 0x50
    tagBV *physUsed;                              // 0x54
};
struct tagSYM {
    char pad[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *root;                                 // 0xc
    int benefit;                                  // 0x10
    tagSYM *assigned;                             // 0x14
    Tuple *field_18;
    int field_1c;
    unsigned long number;                         // 0x20
    char pad_24[8];
    tagBLOCK *first, *last;                        // 0x2c, 0x30
    char pad_34[0xc];
    Tuple *def;                                   // 0x40
    char pad_44[0x18];
    Tuple *useInstr, *use;                        // 0x5c, 0x60
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned short Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned flags2;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; tagBV *set; unsigned char split; };    // 0x24
    union { tagSYM *reg; tagBV *splitSet; };               // 0x28
    int field_2c;
    Tuple *src, *dst;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
struct tagDEFLIST {
    tagDEFLIST *next;
    union { Tuple *instr; tagBV *used; };
};
extern const int RegClass[];
extern const unsigned short g_100277b0[];
struct SplitTls {
    char pad_0[0xca08];
    tagCOBLOCKLIST *freeBlocks;
    char pad_ca0c[0xc];
    int blockCount;
    char pad_ca1c[0xda28 - 0xca1c];
    tagBV *copyRegs;                              // 0xda28
    tagDEFLIST *copyDefs;                         // 0xda2c
    char pad_da30[0xdcb0 - 0xda30];
    unsigned absoluteLine;                        // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned relativeLine;                        // 0xdcbc
    char pad_dcc0[0x115e0 - 0xdcc0];
    tagBV *regs[2];                               // 0x115e0: registers of each class
};
__declspec(thread) SplitTls tls_0;

tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned long SbvNext(tagBV *);
Tuple *RegFindInSrcList(tagSYM *, Tuple *);
Tuple *RegFindInDstList(tagSYM *, Tuple *);
// As in spillcosts.cpp and rewrite.cpp. The link can drop the unused arguments.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && type.Size() <= 16;
}

// Ignores its second argument. Its callers rely on that.
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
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
        return t->type.Size() < 16;
    default:
        return 0;
    }
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

int CanColorPseudoreg(Tuple *, tagSYM *, tagSYM *);
int RegUsedAgain(Tuple *);
void SubsumePseudos(tagFUNC *, tagDEFLIST *);
tagSYM *ColGetGlobreg(unsigned long);
tagDEFLIST *ColGetNewDefList();
void ColFreeDefLists(tagDEFLIST *);
int UsedAgain(Tuple *);
tagSYM *SpillPseudo(tagFUNC *, GLOBREGLASS_ENUM, Tuple *, tagBV *);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
Tuple *ColMakeSplitPoint(Tuple *, tagBV *, tagBV *, tagBV *);
void assert(const unsigned short *, int);
extern const unsigned short g_1001b2f0[];

// ProcessFoldableDefs (0x101bae30, color/misc.cpp) never reads `sym`; the whole-program link knows it, so
// InsertSplitPoints does not load edx for the call.
__declspec(noinline) tagBV *ProcessFoldableDefs(tagDEFLIST *defs, tagSYM *)
{
    if (defs)
        assert(g_1001b2f0, 0x1bd);
    return 0;
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}
static __forceinline void AddDef(tagDEFLIST *&list, Tuple *t)
{
    tagDEFLIST *node = ColGetNewDefList();
    node->next = list;
    node->instr = t;
    list = node;
}

// @ 0x101b9240 open 95% frame: 0x40 instead of 0x44, with different spills for uses and definitions
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *candidates, int limit)
{
    tagDEFLIST *copies = 0;
    tagBV *result = NewSet();
    int pseudos = 0, physical = 0;
    tagBV *live = NewSet();
    tagBV *livePseudos = NewSet();

    // The second entry points to the last block. Visit the blocks in reverse layout order.
    for (tagBLOCK *block = func->blocks[1]; block; block = block->prev) {
        SbvCopy(live, block->liveOut);
        SbvAnd(live, candidates);
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            tls_0.relativeLine = t->line;
            if (t->line)
                tls_0.absoluteLine = func->baseLine + t->line;
            int defs = 0, uses = 0;
            t->split = 0;

            // Inserting the marker may change the links of the old destination.
            bool redundantLoad = false;
            Tuple *next;
            for (Tuple *dst = t->dst; dst; dst = next) {
                next = dst->next;
                if (dst->kind != 1) {
                    if (dst->kind == 0xa) {
                        for (unsigned long bit = SbvNext(dst->set); bit != ~0UL; bit = SbvNext(0))
                            if (SbvTestBit(tls_0.regs[cls], bit))
                                ++defs;
                        SbvOr(block->physUsed, dst->set);
                    }
                    continue;
                }
                if (RegClass[dst->type.BaseType()] != cls)
                    continue;
                tagSYM *reg = dst->reg;
                switch (reg->kind) {
                case 1:
                    if (!SbvTestBit(tls_0.regs[cls], reg->root->number))
                        break;
                    SbvSetBit(block->physUsed, reg->root->number);
                    if (dst->sym->kind == 1) {
                        ++defs;
                    } else if (!RegFindInSrcList(dst->reg, t)) {
                        ++defs;
                        --physical;
                        dst->flags2 |= 0x4000;
                    } else {
                        dst->flags2 &= ~0x4000U;
                    }
                    break;
                case 2: {
                    unsigned long bit = reg->number;
                    if (!SbvTestBit(live, bit)) {
                        Tuple *mark = Tuple::MakeExcept(0x577, dst->type);
                        Tuple::AppendSrc(mark, dst);
                        mark->src->flags2 &= ~15U;
                        mark->src->flags2 |= 0x4000;
                        mark->flags |= 0x10;
                        Tuple::InsertAfter(t, mark);
                        dst->prev = 0;
                    }
                    if (t->opcode == 0x518 && dst->sym->kind == 0xd && SbvTestBit(block->liveIn, bit)) {
                        redundantLoad = true;
                        break;
                    }
                    SbvClrBit(live, bit);
                    if (t->opcode != 0x518) {
                        dst->flags2 &= ~0x20000U;
                        ++defs;
                        if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg->kind == 3 &&
                            !t->src->next && ((1U << t->type.BaseType()) & 0x1e ||
                            t->src->sym->field_18->type.Size() == t->type.Size()) &&
                            !t->dst->next && !SbvTestBit(block->liveIn, bit))
                            AddDef(copies, t);
                    }
                    SbvSetBit(block->live, bit);
                    break;
                }
                case 3:
                    dst->flags2 &= ~0x20000U;
                    if (!RegFindInSrcList(reg, t)) {
                        SbvClrBit(livePseudos, reg->number);
                        --pseudos;
                        ++defs;
                        dst->flags2 |= 0x4000;
                    } else {
                        dst->flags2 &= ~0x4000U;
                    }
                    break;
                default:
                    assert(g_100277b0, 0x519);
                    __assume(0);
                }
                if (redundantLoad)
                    break;
            }
            if (redundantLoad) {
                Tuple *dead = t;
                t = dead->next;
                Tuple::Remove(dead, 0);
                continue;
            }

            // Defs and uses need space on opposite sides of this instruction.
            int pressure = physical + pseudos;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 1)
                    continue;
                src->flags2 &= ~0x200U;
                src->prev = 0;
                if (RegClass[src->type.BaseType()] != cls)
                    continue;
                tagSYM *reg = src->reg;
                switch (reg->kind) {
                case 1:
                    if (!SbvTestBit(tls_0.regs[cls], reg->root->number))
                        break;
                    if (src->sym->kind == 1) {
                        SbvSetBit(block->physUsed, src->reg->root->number);
                    } else {
                        Tuple *dst = RegFindInDstList(src->reg, t);
                        if (dst && dst->sym->kind == 3)
                            src->flags2 &= ~0x4000U;
                        else {
                            ++physical;
                            ++uses;
                            src->flags2 |= 0x4000;
                        }
                    }
                    break;
                case 2: {
                    src->flags2 &= ~0x20000U;
                    if (UsedAgain(src)) {
                        src->flags2 &= ~0x4000U;
                        break;
                    }
                    unsigned long bit = src->reg->number;
                    if (t->opcode != 0x519 && src->sym->kind != 0xd)
                        ++uses;
                    if (SbvTestBit(live, bit)) {
                        src->flags2 &= ~0x4000U;
                    } else {
                        src->flags2 |= 0x4000;
                        SbvSetBit(live, bit);
                    }
                    if (MscIsTupCopy(t, 0) && src->sym->kind != 0xd && t->dst->kind == 1 &&
                        t->dst->reg->kind == 3 && !t->dst->next && !t->src->next) {
                        Tuple *use = t->dst->reg->use;
                        if (use->type.Size() <= src->type.Size() && ((use->flags2 & 0x4000) ||
                            ((src->flags2 & 0x4000) && !SbvTestBit(block->liveOut, bit))))
                            AddDef(copies, t);
                    }
                    break;
                }
                case 3:
                    src->flags2 &= ~0x20000U;
                    if (SbvTestBit(livePseudos, reg->number) || RegUsedAgain(src)) {
                        src->flags2 &= ~0x4000U;
                    } else {
                        SbvSetBit(livePseudos, src->reg->number);
                        ++uses;
                        ++pseudos;
                        src->flags2 |= 0x4000;
                    }
                    if (MscIsTupCopy(t, 0) && t->dst->kind == 1 && t->dst->reg->kind == 1 &&
                        src == t->src && CanColorPseudoreg(t, src->reg, t->dst->reg->root)) {
                        --pseudos;
                        ++physical;
                    } else {
                        src->reg->useInstr = t;
                        src->reg->use = src;
                    }
                    break;
                default:
                    assert(g_100277b0, 0x638);
                    __assume(0);
                }
            }

            pressure += defs > uses ? defs : uses;
            if (!(t->kind == 0x15 && t->opcode == 0x555) && pressure > limit) {
                int spill = pressure - limit;
                pseudos -= spill;
                pressure -= spill;
                do {
                    tagSYM *reg = SpillPseudo(func, cls, t, livePseudos);
                    SbvClrBit(livePseudos, reg->number);
                } while (--spill);
            }
            if (pressure >= limit) {
                Tuple *point = ColMakeSplitPoint(t, live, 0, 0);
                if (point) {
                    SbvOr(result, point->splitSet);
                    block->flags |= 0x40000;
                }
            }
        }
    }
    SbvFree(live);
    if (copies) {
        SubsumePseudos(func, copies);
        ColFreeDefLists(copies);
    }
    if (!result->head) {
        SbvFree(result);
        return 0;
    }
    for (unsigned long bit = SbvNext(result); bit != ~0UL; bit = SbvNext(0))
        ColGetGlobreg(bit)->flags |= 2;
    return result;
}

// @ 0x101ba150 open 94% regalloc: the destination walk and pressure counters occupy different slots in the same 0x48 frame
tagBV *InsertSplitPoints(tagFUNC *func, tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *candidates,
                         tagBV *conflicts, tagBV *exclude, int limit)
{
    tagDEFLIST *foldable = 0;
    unsigned long number = sym->number;
    tagBV *result = NewSet();
    tagBV *live = NewSet();
    tagBV *physical = NewSet();
    int pseudos = 0;
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        if (!SbvTestBit(block->live, number))
            continue;
        SbvCopy(live, block->liveOut);
        SbvCopy(physical, block->physOut);
        SbvAnd(live, candidates);
        SbvAnd(physical, tls_0.regs[cls]);
        int pressure = SbvCount(physical);
        int active;
        if (SbvTestBit(live, number)) {
            ++pressure;
            active = 1;
        } else {
            active = 0;
        }

        Tuple *prev;
        for (Tuple *t = block->last; t != block->first; t = prev) {
            prev = t->prev;
            if (!(t->flags & 1))
                continue;
            tls_0.relativeLine = t->line;
            if (t->line)
                tls_0.absoluteLine = func->baseLine + t->line;
            int defs = 0, uses = 0;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == 1) {
                    if (RegClass[dst->type.BaseType()] != cls)
                        continue;
                    tagSYM *reg = dst->reg;
                    switch (reg->kind) {
                    case 1:
                        if (!SbvTestBit(tls_0.regs[cls], reg->root->number))
                            break;
                        if (dst->sym->kind == 1) {
                            ++defs;
                        } else if (dst->flags2 & 0x4000) {
                            if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg->kind == 2 &&
                                t->src->reg->assigned == reg->root)
                                break;
                            --pressure;
                            ++defs;
                            SbvClrBit(physical, reg->root->number);
                        }
                        break;
                    case 2:
                        if (reg->assigned) {
                            if (RegFindInSrcList(reg, t))
                                break;
                            SbvClrBit(live, reg->number);
                            if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg->kind == 2 &&
                                t->src->reg->assigned == reg->assigned)
                                break;
                            unsigned long bit = reg->assigned->number;
                            if (SbvTestBit(physical, bit)) {
                                --pressure;
                                SbvClrBit(physical, bit);
                            }
                            ++defs;
                        } else if (reg == sym) {
                            if (RegFindInSrcList(reg, t)) {
                                SbvOr(conflicts, live);
                                break;
                            }
                            unsigned long bit = reg->number;
                            if (!SbvTestBit(live, bit)) {
                                Tuple *mark = Tuple::MakeExcept(0x577, dst->type);
                                Tuple::AppendSrc(mark, dst);
                                mark->src->flags2 &= ~15U;
                                mark->src->flags2 |= 0x4000;
                                mark->flags |= 0x10;
                                Tuple::InsertAfter(t, mark);
                                dst->prev = 0;
                                SbvOr(conflicts, live);
                                break;
                            }
                            SbvClrBit(live, bit);
                            --pressure;
                            active = 0;
                            ++defs;
                            unsigned long omit = 0;
                            if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg->kind == 2) {
                                tagSYM *from = t->src->reg;
                                if (from->assigned) {
                                    AddDef(tls_0.copyDefs, t);
                                } else {
                                    unsigned long fromBit = from->number;
                                    omit = SbvTestBit(conflicts, fromBit) ? 0 : fromBit;
                                    if ((t->src->flags2 & 0x4000) || omit)
                                        SbvSetBit(tls_0.copyRegs, t->src->reg->number);
                                }
                            }
                            SbvOr(conflicts, live);
                            if (omit)
                                SbvClrBit(conflicts, omit);
                        } else {
                            unsigned long bit = reg->number;
                            SbvClrBit(live, bit);
                            if (t->opcode != 0x518)
                                ++defs;
                            if (active) {
                                if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg == sym &&
                                    !RegFindInDstList(sym, t))
                                    break;
                                SbvSetBit(conflicts, bit);
                            }
                        }
                        break;
                    case 3:
                        if (dst->flags2 & 0x4000) {
                            --pseudos;
                            ++defs;
                        }
                        break;
                    default:
                        assert(g_100277b0, 0x128a);
                        __assume(0);
                    }
                } else if (dst->kind == 0xa) {
                    for (unsigned long bit = SbvNext(dst->set); bit != ~0UL; bit = SbvNext(0))
                        if (SbvTestBit(tls_0.regs[cls], bit))
                            ++defs;
                }
            }

            int before = pressure + pseudos;
            int extra = 0;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 1)
                    continue;
                if (RegClass[src->type.BaseType()] != cls)
                    continue;
                tagSYM *reg = src->reg;
                switch (reg->kind) {
                case 1:
                    if (SbvTestBit(tls_0.regs[cls], reg->root->number) && src->sym->kind != 1 &&
                        (src->flags2 & 0x4000) && !SbvTestBit(physical, reg->root->number)) {
                        ++pressure;
                        ++uses;
                        SbvSetBit(physical, reg->root->number);
                    }
                    break;
                case 2:
                    if (reg->assigned) {
                        if (SbvTestBit(live, reg->number))
                            break;
                        SbvSetBit(live, reg->number);
                        unsigned long bit = reg->assigned->number;
                        if (!SbvTestBit(physical, bit)) {
                            ++pressure;
                            ++uses;
                            SbvSetBit(physical, bit);
                        }
                    } else if (reg == sym) {
                        if (!SbvTestBit(live, reg->number)) {
                            SbvSetBit(live, reg->number);
                            ++pressure;
                            ++uses;
                            active = 1;
                            if (MscIsTupCopy(t, 0) && t->dst->kind == 1 && t->dst->reg->kind == 2)
                                SbvSetBit(tls_0.copyRegs, t->dst->reg->number);
                        }
                        Tuple *dst = t->dst;
                        if (dst && dst->kind == 1 && dst->reg->kind == 2 && !(dst->reg->flags & 4) &&
                            !dst->reg->assigned && dst->reg->def == t && !UsedAgain(src))
                            AddDef(foldable, t);
                        if (MscIsTupCopy(t, 0) && !(src->flags2 & 0x4000) && src == t->src &&
                            t->dst->kind == 1) {
                            dst = t->dst;
                            if ((dst->reg->kind == 1 && dst->sym->kind == 3) ||
                                (dst->reg->kind == 2 && dst->reg->assigned))
                                AddDef(tls_0.copyDefs, t);
                        }
                    } else if (!UsedAgain(src)) {
                        if (t->opcode != 0x519 && src->sym->kind != 0xd)
                            ++uses;
                        if (src->flags2 & 0x4000)
                            SbvSetBit(live, reg->number);
                        else
                            ++extra;
                    }
                    break;
                case 3:
                    if (src->flags2 & 0x4000) {
                        ++uses;
                        ++pseudos;
                    }
                    break;
                default:
                    assert(g_100277b0, 0x137d);
                    __assume(0);
                }
            }

            int needed = before;
            needed += defs > uses ? defs : uses;
            if (needed > limit) {
                int spill = needed - limit;
                pseudos -= spill;
                needed -= spill;
                do {
                    SpillPseudo(func, cls, t, live);
                    prev = t->prev;
                } while (--spill);
            }
            if (needed < limit || (t->split & 1))
                continue;

            tagBV *split = NewSet();
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 1 || src->sym->kind != 0xd || RegClass[src->type.BaseType()] != cls ||
                    src->reg == sym || src->reg->assigned)
                    continue;
                if (!(src->flags2 & 0x4000))
                    --extra;
                SbvSetBit(split, src->reg->number);
                src = GrgChangeRegToImmed(t, src, src->sym);
            }
            if (extra > 0 && extra > uses - defs) {
                extra -= uses - defs;
                do {
                    tagSYM *best = 0;
                    for (Tuple *src = t->src; src; src = src->next) {
                        if (src->kind != 1)
                            continue;
                        tagSYM *reg = src->reg;
                        if (reg->kind == 2 && reg != sym && RegClass[src->type.BaseType()] == cls &&
                            !reg->assigned && !(src->flags2 & 0x4000) && (!best || reg->benefit < best->benefit))
                            best = reg;
                    }
                    SbvSetBit(split, best->number);
                } while (--extra);
            }
            Tuple *point = ColMakeSplitPoint(t, live, exclude, split);
            SbvFree(split);
            if (point) {
                SbvOr(result, point->splitSet);
                block->flags |= 0x40000;
            }
            t->split |= 1;
        }
        if (block == sym->last)
            break;
    }
    SbvFree(live);
    SbvFree(physical);
    if (foldable) {
        tagBV *folded = ProcessFoldableDefs(foldable, sym);
        if (folded) {
            SbvMinus(conflicts, folded);
            SbvMinus(result, folded);
            SbvFree(folded);
        }
        ColFreeDefLists(foldable);
    }
    SbvMinus(conflicts, exclude);
    if (!result->head) {
        SbvFree(result);
        return 0;
    }
    return result;
}

void SbvFreeList(tagBV *);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
tagBV *SbvCreateFrom(tagBV *);
Tuple *ColMakeSplitPointOne(Tuple *, unsigned long);
tagCOBLOCKLIST *ColGetNewBlockList();
int BlockSplitsOne(tagSYM *, tagBLOCK *, tagBV *, int, tagBV *);
void BlockSplits(tagBLOCK *, tagSYM *, tagBV *);

static __forceinline void SplitExit(tagBLOCK *block, tagSYM *sym)
{
    unsigned char kind = block->last->prev->kind;
    if (kind == 0x1b)
        SbvSetBit(block->last->prev->splitSet, sym->number);
    else
        ColMakeSplitPointOne(block->last->prev, sym->number);
    block->flags |= 0x40000;
}

static __forceinline void QueueSuccessor(tagCOBLOCKLIST *&list, tagARC *edge, int group)
{
    tagCOBLOCKLIST *p = ColGetNewBlockList();
    p->block = edge->to;
    p->next = list;
    list = p;
    edge->to->group = group;
}

// @ 0x101b9d50 open 94% regalloc: symbol in esi instead of ebx, and the split-exit check keeps the previous tuple in ecx
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *available)
{
    int group = 0;
    tagBV *freeRegs = NewSet();
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        if (!SbvTestBit(block->live, sym->number))
            continue;
        if (!block->visited) {
            block->visited = -1;
            ++group;
            if (!block->group) {
                block->group = group;
                SbvFreeList(freeRegs);
            } else {
                SbvCopy(freeRegs, available);
            }

            tagCOBLOCKLIST *pending = 0;
            tagARC *edge;
            if (BlockSplitsOne(sym, block, freeRegs, 1, available) && SbvTestBit(block->liveOut, sym->number)) {
                for (edge = block->succ; edge; edge = edge->nextSucc)
                    if (edge->to->group)
                        break;
                if (edge) {
                    SplitExit(block, sym);
                } else {
                    for (edge = block->succ; edge; edge = edge->nextSucc)
                        if (SbvTestBit(edge->to->liveIn, sym->number))
                            QueueSuccessor(pending, edge, group);
                }
            }

            // Process one breadth-first round at a time, recycling the list nodes.
            while (pending) {
                tagCOBLOCKLIST *list = pending;
                pending = 0;
                while (list) {
                    tagBLOCK *next = list->block;
                    tagCOBLOCKLIST *p = list;
                    list = list->next;
                    p->next = tls_0.freeBlocks;
                    tls_0.freeBlocks = p;
                    if (!BlockSplitsOne(sym, next, freeRegs, 0, available) ||
                        !SbvTestBit(next->liveOut, sym->number))
                        continue;
                    for (edge = next->succ; edge; edge = edge->nextSucc)
                        if (edge->to->group && edge->to->group != group)
                            break;
                    if (edge) {
                        SplitExit(next, sym);
                    } else {
                        for (edge = next->succ; edge; edge = edge->nextSucc)
                            if (!edge->to->group && SbvTestBit(edge->to->liveIn, sym->number))
                                QueueSuccessor(pending, edge, group);
                    }
                }
            }
        }
        if (block == sym->last)
            break;
    }
    SbvFree(freeRegs);
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        block->group = 0;
        block->visited = 0;
        if (block == sym->last)
            break;
    }
}

static __forceinline void SplitEntry(tagBLOCK *block, tagBV *regs)
{
    if (block->first->next->kind == 0x1b)
        SbvOr(block->first->next->splitSet, regs);
    else
        ColMakeSplitPoint(block->first, 0, 0, regs);
}

static __forceinline void SplitExit(tagBLOCK *block, tagBV *regs)
{
    if (block->last->prev->kind == 0x1b)
        SbvOr(block->last->prev->splitSet, regs);
    else
        ColMakeSplitPoint(block->last->prev, 0, 0, regs);
}

// Groups are numbered from one and linked in reverse creation order.
static __forceinline tagDEFLIST *FindGroup(tagDEFLIST *groups, int count, int group)
{
    while (count != group) {
        groups = groups->next;
        --count;
    }
    return groups;
}

// @ 0x101b9970 open 92% frame: 0x24 instead of 0x1c, with extra spills during the adjacent group searches
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *regs, tagBV *available)
{
    tagDEFLIST *groups = 0;
    if (SbvCount(regs) < 3 || tls_0.blockCount < 100) {
        for (unsigned long bit = SbvNext(regs); bit != ~0UL; bit = SbvNext(0))
            InsertAdditionalSplitsOne(ColGetGlobreg(bit), available);
        return;
    }

    tagBV *freeRegs = NewSet();
    tagBV *common = NewSet();
    int count = 0;
    tagBLOCK *work = 0;
    for (tagBLOCK *block = func->blocks[0]; block; block = block->next) {
        if (!SbvAnyCommon(block->live, regs))
            continue;
        block->workNext = work;
        work = block;
        SbvCopy(freeRegs, available);
        SbvMinus(freeRegs, block->physUsed);
        if (!freeRegs->head) {
            for (unsigned long bit = SbvNext(regs); bit != ~0UL; bit = SbvNext(0))
                BlockSplits(block, ColGetGlobreg(bit), available);
            continue;
        }

        // Join a neighbouring group only when at least one register remains free.
        int group;
        tagDEFLIST *match;
        tagARC *arc;
        for (arc = block->pred; arc; arc = arc->nextPred) {
            group = arc->from->group;
            if (group) {
                match = FindGroup(groups, count, group);
                SbvCopy(common, freeRegs);
                SbvMinus(common, match->used);
                if (common->head)
                    break;
            }
        }
        if (!arc) {
            for (arc = block->succ; arc; arc = arc->nextSucc) {
                group = arc->to->group;
                if (group) {
                    match = FindGroup(groups, count, group);
                    SbvCopy(common, freeRegs);
                    SbvMinus(common, match->used);
                    if (common->head)
                        break;
                }
            }
        }
        if (arc) {
            block->group = group;
            SbvOr(match->used, block->physUsed);
        } else {
            tagDEFLIST *node = ColGetNewDefList();
            node->used = SbvCreateFrom(block->physUsed);
            node->next = groups;
            groups = node;
            block->group = ++count;
        }
    }

    for (tagBLOCK *block = work; block; block = block->workNext) {
        int group = block->group;
        if (!group) {
            SplitEntry(block, regs);
            SplitExit(block, regs);
            block->flags |= 0x40000;
            continue;
        }

        // If every edge crosses a group boundary, split once inside this block.
        // Otherwise place the splits at the far ends of just the crossing edges.
        int same = 0, total = 0;
        for (tagARC *arc = block->pred; arc; arc = arc->nextPred) {
            ++total;
            if (arc->from->group == group)
                ++same;
        }
        if (same < total) {
            if (!same) {
                SplitEntry(block, regs);
                block->flags |= 0x40000;
            } else {
                for (tagARC *arc = block->pred; arc; arc = arc->nextPred) {
                    if (arc->from->group != group) {
                        SplitExit(arc->from, regs);
                        arc->from->flags |= 0x40000;
                    }
                }
            }
        }
        same = total = 0;
        for (tagARC *arc = block->succ; arc; arc = arc->nextSucc) {
            ++total;
            if (arc->to->group == group)
                ++same;
        }
        if (same < total) {
            if (!same) {
                SplitExit(block, regs);
                block->flags |= 0x40000;
            } else {
                for (tagARC *arc = block->succ; arc; arc = arc->nextSucc) {
                    if (arc->to->group != group) {
                        SplitEntry(arc->to, regs);
                        arc->to->flags |= 0x40000;
                    }
                }
            }
        }
    }
    while (work) {
        tagBLOCK *next = work->workNext;
        work->group = 0;
        work->workNext = 0;
        work = next;
    }
    SbvFree(freeRegs);
    SbvFree(common);
    if (groups)
        ColFreeDefLists(groups);
}
