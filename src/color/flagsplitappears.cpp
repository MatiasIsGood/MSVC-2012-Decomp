// build: ltcg
// Flagging first and last appearances of split global registers in each block.
struct tagLOOP;
struct tagSYM;
struct LiveBlock;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned flags2;                                    // 0x1c
    unsigned short volatile line;                       // 0x20
    unsigned short field_22;                            // 0x22
    tagSYM *sym;                                        // 0x24
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    union {
        Tuple *src;                                     // 0x30
        unsigned splitMask;                             // 0x30
    };
    Tuple *dst;                                         // 0x34

    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
};

struct tagSYM {
    unsigned short typeBits;                            // 0x00
    unsigned short field_2;                             // 0x02
    int field_4;                                        // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char flags;                                // 0x09
    unsigned short field_a;                             // 0x0a
    int field_c;                                        // 0x0c
    int field_10;                                       // 0x10
    unsigned bitMask;                                   // 0x14
};

struct LiveBlock {
    char pad_0[0x1c];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    unsigned liveIn;                                    // 0x24
    unsigned liveOut;                                   // 0x28
    char pad_2c[0x30];                                  // 0x2c..0x5b
    unsigned extraUse;                                  // 0x5c
    char pad_60[0x4c];                                  // 0x60..0xab
    tagLOOP *loop;                                      // 0xac
};

struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next;                               // 0x00
    tagCOBLOCKLIST *prev;                               // 0x04
    LiveBlock *block;                                   // 0x08
};

struct tagFUNC {
    char pad_0[0x48];
    unsigned baseLine;                                  // 0x48
};

struct FlagTls {
    char pad_0[0xdcb0];
    unsigned absoluteLine;                              // 0xdcb0
    char pad_dcb4[8];
    unsigned line;                                      // 0xdcbc
};

__declspec(thread) FlagTls tls_0;

extern const unsigned short g_1001b2f0[];
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
Tuple *__fastcall CmdInsertExit(tagSYM *sym, tagSYM *reg, Tuple *t);
int __fastcall LiveAtLoopEdges(tagLOOP *loop, unsigned int mask);
void __fastcall GrgUpdateLoopRefs(tagLOOP *loop, tagSYM *sym);

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

__declspec(noinline) int __fastcall UsedAgain(Tuple *t)
{
    tagSYM *reg = t->reg;
    for (Tuple *p = t->next; p; p = p->next)
        if (p->kind == 1 && p->reg == reg)
            return 1;
    return 0;
}

static __forceinline bool IsReg(Tuple *op)
{
    unsigned char k = op->kind;
    return k == 1 || k == 1;
}

static __forceinline unsigned SplitMaskOf(Tuple *t)
{
    unsigned *p = &t->splitMask;
    return *p ? *p : 0;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.line = t->line;
    unsigned l = t->line;
    if ((unsigned short)l)
        tls_0.absoluteLine = t->line + func->baseLine;
}

static __forceinline void FlagInstr(tagFUNC *func, LiveBlock *b, Tuple *t,
                                    unsigned &live, unsigned &dead, unsigned &extra)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (!IsReg(u))
            continue;
        tagSYM *reg = u->reg;
        if (reg->kind != 2 || !(reg->flags & 2))
            continue;
        unsigned mask = reg->bitMask;
        if (u->prev && !(reg->flags & 0x10) && (extra & mask)) {
            u->prev = 0;
            SetLine(func, t);
            Tuple *exitTup = CmdInsertExit(u->sym, reg, t);
            if (!(dead & mask))
                exitTup->src->flags2 |= 0x10000;
            else
                exitTup->src->flags2 &= ~0x10000U;
            if (live & mask)
                exitTup->src->flags2 &= ~0x4000U;
            else
                exitTup->src->flags2 |= 0x4000;
        }
        unsigned notMask = ~mask;
        extra &= notMask;
        if (b->loop && !LiveAtLoopEdges(b->loop, mask))
            GrgUpdateLoopRefs(b->loop, u->sym);
        unsigned flags2 = u->flags2;
        if (flags2 & 0xf) {
            if (!(dead & mask))
                flags2 |= 0x10000;
            else
                flags2 &= ~0x10000U;
            live &= notMask;
        } else {
            if (!(live & mask)) {
                if (t->opcode == 0x518) {
                    dead |= mask;
                    Tuple::Remove(t, 0);
                    return;
                }
                if (!u->prev && !(((unsigned short)u->type.bits ^ u->sym->typeBits) & 0xfff)) {
                    if (!(flags2 & 0x20000)) {
                        tls_0.line = t->line;
                        unsigned l = t->line;
                        if ((unsigned short)l)
                            tls_0.absoluteLine = l + func->baseLine;
                        assert(g_1001b2f0, 0x25b);
                    }
                    assert(g_1001b2f0, 0x1ac);
                }
            } else {
                live &= notMask;
            }
            if (!(dead & mask)) {
                dead |= mask;
                flags2 |= 0x10000;
            } else {
                flags2 &= ~0x10000U;
            }
        }
        u->flags2 = flags2;
    }

    for (Tuple *u = t->src; u; u = u->next) {
        if (u->kind != 1)
            continue;
        tagSYM *reg = u->reg;
        if (reg->kind != 2 || !(reg->flags & 2))
            continue;
        unsigned mask = reg->bitMask;
        if (!(dead & mask))
            u->flags2 |= 0x10000;
        else
            u->flags2 &= ~0x10000U;
        unsigned flags2 = u->flags2;
        if (flags2 & 0x4000)
            extra &= ~mask;
        if (!(live & mask) && !UsedAgain(u)) {
            flags2 |= 0x4000;
            live |= mask;
        } else {
            flags2 &= ~0x4000U;
        }
        u->flags2 = flags2;
    }
}

// @ 0x101b8990 layout 0,*
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *list)
{
    for (; list; list = list->next) {
        LiveBlock *b = list->block;
        unsigned live = b->liveOut;
        Tuple *t = b->last;
        unsigned extra = b->extraUse;
        unsigned dead = ~live;
        Tuple *prev;
        for (; t != b->first; t = prev) {
            prev = t->prev;
            if (!(t->flags & 1)) {
                if (t->kind == 0x1b) {
                    dead |= SplitMaskOf(t);
                    live &= ~t->splitMask;
                    extra |= SplitMaskOf(t);
                }
                continue;
            }
            FlagInstr(func, b, t, live, dead, extra);
        }
    }
}
