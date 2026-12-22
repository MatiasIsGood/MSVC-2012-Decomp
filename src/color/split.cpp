// build: ltcg
// Splitting and folding of global registers in the old register allocator.
enum GLOBREGLASS_ENUM { GLOBREGLASS_I = 0, GLOBREGLASS_F = 1 };
enum tagMEMPOOL { MEMPOOL_COLOR = 8, MEMPOOL_COLOR_BV = 9, MEMPOOL_15 = 15 };

struct tagBV {
    void *head;                                         // 0x00
    unsigned char pool;                                 // 0x04
};

class TupleType {
public:
    unsigned bits;                                      // 0x00
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static unsigned char __fastcall EquivType(const TupleType &a, const TupleType &b);
};

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

struct tagSYM;
struct tagBLOCK;
struct tagCOBLOCKLIST;

class Tuple {
public:
    int field_0;                                        // 0x00
    Tuple *next;                                        // 0x04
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
        tagSYM *sym;                                    // 0x24
        tagBV *killed;                                  // 0x24
    };
    union {
        tagSYM *reg;                                    // 0x28
        tagBV *splitSet;                                // 0x28
    };
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static int __fastcall CmpInstrs(Tuple *a, Tuple *b);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagSYM {
    int field_0;                                        // 0x00
    tagSYM *variable;                                   // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned char marks;                                // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c
    int priority;                                       // 0x10
    union {
        tagSYM *phys;                                   // 0x14
        unsigned long bitMask;                          // 0x14
    };
    union {
        tagSYM *nextList;                               // 0x18
        Tuple *copyTuple;                               // 0x18
    };
    tagSYM *prevList;                                   // 0x1c
    unsigned long regno;                                // 0x20
    tagBV *available;                                   // 0x24
    int field_28;                                       // 0x28
    tagBLOCK *firstBlock;                               // 0x2c
    tagBLOCK *lastBlock;                                // 0x30
    tagSYM *classNext;                                  // 0x34
    int field_38;                                       // 0x38
    void *prefs;                                        // 0x3c
    Tuple *def;                                         // 0x40
    int benefit;                                        // 0x44
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[0x14];                                   // 0x04..0x17
    unsigned flags;                                     // 0x18
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x1c];                                  // 0x24..0x3f
    tagBV *physIn;                                      // 0x40
    tagBV *physOut;                                     // 0x44
    tagBV *liveIn;                                      // 0x48
    tagBV *liveOut;                                     // 0x4c
    tagBV *touched;                                     // 0x50
    tagBV *physTouched;                                 // 0x54
};

struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next;                               // 0x00
    tagCOBLOCKLIST *prev;                               // 0x04
    tagBLOCK *block;                                    // 0x08
    tagBV *physIn;                                      // 0x0c
    tagBV *physOut;                                     // 0x10
};

struct tagFUNC {
    char pad_0[8];
    tagBLOCK **blocks;                                  // 0x08
};

struct CContext {
    char pad_8[0xca18];
    tagSYM *globregs[0x400];                            // 0xca20
    char pad_da20[0x2e8];
    int favorSpeed;                                     // 0xdd08
    char pad_dd0c[0x1f4];
    tagBV *globregsOfClass[8];                          // 0xdf00
};

struct ThreadBlock {
    int field_0[2];
    CContext context;
};

__declspec(thread) ThreadBlock tls_0;

extern const unsigned short g_1001b2f0[];
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);

void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNext(tagBV *bv);
unsigned char __fastcall SbvAnyCommon(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall SbvMinus(tagBV *to, tagBV *from);
tagBV *__fastcall SbvCreateFrom(tagBV *from);
tagSYM *__fastcall ColGetGlobreg(unsigned long regno);
tagCOBLOCKLIST *__fastcall ColGetNewBlockList();
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg);
int __fastcall CreateGenAndKill(tagCOBLOCKLIST *first, tagBV *split);
void __fastcall ComputeNewLiveness(tagCOBLOCKLIST *first, tagCOBLOCKLIST *last, int extra);
void __fastcall NewLiveRanges(tagSYM *list);
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *first);
void __fastcall RewriteSplitGlobregs(tagFUNC *func, tagCOBLOCKLIST *first, tagBV *globregs);
void __fastcall ColRemoveGlobregFromHashTable(tagSYM *sym, int flag);
Tuple *__fastcall RegFindInSrcList(tagSYM *sym, Tuple *t);

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstrBB(Tuple *t)
{
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->flags & 1)
            return p;
        if (p->kind == 0x19)
            return 0;
    }
    return 0;
}

static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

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
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}

static __forceinline bool IsReg(Tuple *op)
{
    unsigned char k = op->kind;
    return k == 1 || k == 1;
}

static __forceinline tagSYM *PhysOf(tagSYM *sym)
{
    tagSYM **f = &sym->phys;
    return *f ? *f : 0;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    Tuple **f = &sym->def;
    return *f ? *f : 0;
}

static __forceinline Tuple *CopyTupleOf(tagSYM *sym)
{
    Tuple **f = &sym->copyTuple;
    return *f ? *f : 0;
}

static __forceinline int FavorSpeed()
{
    CContext *ctx = &tls_0.context;
    __assume(ctx != 0);
    return ctx->favorSpeed;
}

// @ 0x101b7640 forced reg _next$1 ecx
void __fastcall ColProcessSplitGlobregs(tagFUNC *func, tagBV *split, int cls)
{
    tagSYM *head = ColGetGlobreg(SbvNext(split));
    head->flags &= ~2;
    head->phys = 0;
    head->nextList = 0;
    tagSYM *tail = head;
    for (unsigned long r = SbvNext(0); r != (unsigned long)-1; r = SbvNext(0)) {
        tagSYM *sym = ColGetGlobreg(r);
        sym->phys = 0;
        sym->flags &= ~2;
        sym->nextList = 0;
        tail->nextList = sym;
        tail = sym;
    }

    tagCOBLOCKLIST *last = 0;
    tagCOBLOCKLIST *first = 0;
    for (tagBLOCK *b = *func->blocks; b; b = b->next) {
        if (SbvAnyCommon(b->touched, split)) {
            tagCOBLOCKLIST *node = ColGetNewBlockList();
            node->next = 0;
            node->block = b;
            node->prev = last;
            if (!last) {
                last = node;
                first = node;
            } else {
                last->next = node;
                last = node;
            }
            b->flags &= ~0x40000U;
            SbvMinus(b->liveIn, split);
            SbvMinus(b->liveOut, split);
            node->physIn = b->physIn;
            node->physOut = b->physOut;
            b->flags |= 1;
        } else {
            b->flags &= ~1U;
            if (b->flags & 0x40000) {
                b->flags &= ~0x40000U;
                Tuple *next;
                for (Tuple *t = b->first; t != b->last; t = next) {
                    next = t->next;
                    if (t->kind == 0x1b) {
                        SbvFree(t->splitSet);
                        t->splitSet = 0;
                        Tuple::Remove(t, 0);
                    }
                }
            }
        }
    }

    tagSYM *cur = head;
    tagSYM *batch = head;
    for (;;) {
        unsigned long mask = 1;
        for (; cur; cur = cur->nextList) {
            cur->flags |= 2;
            cur->bitMask = mask;
            mask += mask;
            if (!mask)
                break;
        }
        cur = cur ? cur->nextList : 0;

        int extra = CreateGenAndKill(first, split);
        ComputeNewLiveness(first, last, extra);
        NewLiveRanges(batch);
        FlagSplitAppears(func, first);
        if (!cur)
            break;

        for (; batch != cur; batch = batch->nextList) {
            batch->bitMask = 0;
            batch->flags &= ~2;
        }
    }

    for (tagCOBLOCKLIST *p = first; p; p = p->next) {
        tagBLOCK *b = p->block;
        b->physIn = p->physIn;
        b->physOut = p->physOut;
        SbvMinus(b->touched, split);
        b->flags &= ~1U;
    }

    SbvFree(split);
    for (tagSYM *s = head; s; s = s->nextList)
        s->flags |= 2;

    RewriteSplitGlobregs(func, first, tls_0.context.globregsOfClass[cls]);

    do {
        tagSYM *sym = head;
        head = head->nextList;
        ColRemoveGlobregFromHashTable(sym, 0);
    } while (head);
}

static __forceinline int IsSymRef(Tuple *op)
{
    int isRef = (1 << op->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline void SetFlag4(tagSYM *reg)
{
    unsigned char f = reg->flags | 4;
    if (f)
        reg->flags = f;
    else
        reg->flags = f;
}

// @ 0x101b8c80 open
void __fastcall FoldTooCheapDefs(tagFUNC *func, tagBV *)
{
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *u = t->src; u; u = u->next) {
            if (!IsReg(u))
                continue;
            tagSYM *reg = u->reg;
            if (reg->kind != 2 || (reg->flags & 4))
                continue;
            if (u->flags2 & 0x80) {
                if (reg->def)
                    assert(g_1001b2f0, 0x1fb);
                reg->flags |= 4;
            } else if (MscIsTupCopy(t, 0) && IsReg(t->dst) && !t->dst->next && !t->src->next &&
                       reg->def && FavorSpeed() && RegFindInSrcList(t->dst->reg, reg->def)) {
                reg->copyTuple = t;
            } else {
                SetFlag4(reg);
            }
        }
        for (Tuple *u = t->dst; u; u = u->next) {
            if (!IsReg(u))
                continue;
            tagSYM *reg = u->reg;
            if (reg->kind != 2)
                continue;
            if (!reg->def) {
                Tuple *prev = Tuple::FindPrevInstrBB(t);
                if (!MscIsTupCopy(t, 0) ||
                    !IsSymRef(t->src) ||
                    !CopyTupleOf(t->src->sym) ||
                    CopyTupleOf(t->src->sym) != prev) {
                    u->reg->def = t;
                }
                assert(g_1001b2f0, 0x1f2);
            } else if (!(reg->flags & 4)) {
                if (DefOf(reg)->opcode != t->opcode || Tuple::CmpInstrs(DefOf(reg), t))
                    u->reg->flags |= 4;
            }
        }
    }

    for (int i = 0; i < 0x400; i++) {
        for (tagSYM *s = tls_0.context.globregs[i]; s; ) {
            tagSYM *next = s->classNext;
            if (!(s->flags & 4) && s->copyTuple) {
                tagBLOCK *b = s->lastBlock;
                if (SbvTestBit(b->liveOut, s->regno))
                    s->copyTuple = b->last;
                assert(g_1001b2f0, 0x203);
            }
            s = next;
        }
    }

    for (int i = 0; i < 0x400; i++) {
        for (tagSYM *s = tls_0.context.globregs[i]; s; s = s->classNext) {
            s->copyTuple = 0;
            s->def = 0;
            s->flags &= ~4;
        }
    }
}
