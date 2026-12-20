// build: ltcg
// Split-point insertion and subsumption in the old register allocator.
enum GLOBREGLASS_ENUM { GLOBREGLASS_I, GLOBREGLASS_F };
enum tagMEMPOOL { MEMPOOL_9 = 9 };
class Tuple;
struct tagBV { void *head; unsigned char pool; };
struct tagFUNC { char pad[0x48]; unsigned baseLine; };
struct tagBLOCK {
    tagBLOCK *next;
    char pad[0x14];
    unsigned flags;                               // 0x18
    Tuple *first, *last;
    char pad_24[0x20];
    tagBV *physOut;                               // 0x44
    int field_48;
    tagBV *liveOut;                               // 0x4c
    tagBV *live;                                  // 0x50
};
struct tagSYM {
    char pad[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *root;                                 // 0xc
    int benefit;                                  // 0x10
    tagSYM *assigned;                             // 0x14
    char pad_18[8];
    unsigned long number;                         // 0x20
    char pad_24[8];
    tagBLOCK *first, *last;                        // 0x2c, 0x30
    char pad_34[0xc];
    Tuple *def;                                   // 0x40
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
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
    union { tagSYM *sym; tagBV *set; unsigned split; };    // 0x24
    union { tagSYM *reg; tagBV *splitSet; };               // 0x28
    int field_2c;
    Tuple *src, *dst;
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
struct tagDEFLIST { tagDEFLIST *next; Tuple *instr; };
extern const int RegClass[];
extern const unsigned short g_100277b0[];
// The standalone LTCG link places this part of the thread block at +0x1b0.
struct SplitTls {
    char field_1b0[0xda28 - 0x1b0];
    tagBV *da28;                                  // 0xda28
    tagDEFLIST *da2c;                             // 0xda2c
    char pad_da30[0xdcb0 - 0xda30];
    unsigned dcb0;                                // 0xdcb0: line of the current function's base
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned dcbc;                                // 0xdcbc: current line
    char pad_dcc0[0x115e0 - 0xdcc0];
    tagBV *regs[2];                               // 0x115e0: registers of each class
};
extern __declspec(thread) SplitTls tls_1b0;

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
int MscIsTupCopy(Tuple *, int);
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

// @ 0x101b9240 open other: computes initial split points across a function with a large nested loop structure; source shape not yet found
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *a, int b)
{
    (void)func; (void)cls; (void)a; (void)b; return 0;
}

// @ 0x101ba150 open 93% regalloc: destination and source walks differ in temporary lifetimes and split selection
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
        if (SbvTestBit(block->live, number)) {
            SbvCopy(live, block->liveOut);
            SbvCopy(physical, block->physOut);
            SbvAnd(live, candidates);
            SbvAnd(physical, tls_1b0.regs[cls]);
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
                tls_1b0.dcbc = t->line;
                if (t->line)
                    tls_1b0.dcb0 = func->baseLine + t->line;
                int defs = 0, uses = 0;
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (dst->kind != 1) {
                        if (dst->kind == 0xa) {
                            for (unsigned long bit = SbvNext(dst->set); bit != -1UL; bit = SbvNext(0))
                                if (SbvTestBit(tls_1b0.regs[cls], bit))
                                    ++defs;
                        }
                        continue;
                    }
                    if (RegClass[dst->type.BaseType()] != cls)
                        continue;
                    tagSYM *reg = dst->reg;
                    switch (reg->kind) {
                    case 1:
                        if (!SbvTestBit(tls_1b0.regs[cls], reg->root->number))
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
                            if (!SbvTestBit(live, reg->number)) {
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
                            SbvClrBit(live, reg->number);
                            --pressure;
                            active = 0;
                            ++defs;
                            unsigned long omit = 0;
                            if (MscIsTupCopy(t, 0) && t->src->kind == 1 && t->src->reg->kind == 2) {
                                tagSYM *from = t->src->reg;
                                if (from->assigned) {
                                    AddDef(tls_1b0.da2c, t);
                                } else {
                                    if (!SbvTestBit(conflicts, from->number))
                                        omit = from->number;
                                    if ((t->src->flags2 & 0x4000) || omit)
                                        SbvSetBit(tls_1b0.da28, t->src->reg->number);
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
                        if (SbvTestBit(tls_1b0.regs[cls], reg->root->number) && src->sym->kind != 1 &&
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
                                    SbvSetBit(tls_1b0.da28, t->dst->reg->number);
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
                                    AddDef(tls_1b0.da2c, t);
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

// @ 0x101b9970 open other: inserts additional splits by walking conflict sets across a function; source shape not yet found
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *a, tagBV *b)
{
    (void)func; (void)a; (void)b;
}

// @ 0x101b9d50 open other: inserts a single additional split with symbol-specific logic; source shape not yet found
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *bv)
{
    (void)sym; (void)bv;
}
