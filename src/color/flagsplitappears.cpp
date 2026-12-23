// build: ltcg
// Marking the first and last appearances of the split global registers in each block, after the liveness of the pieces
// has been computed again (old register allocator).
struct tagLOOP;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                                      // 0x00
    __forceinline unsigned short Size() const { return bits & 0xfff; }
};

// A variable or a global register.
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYM *variable;                                   // 0x04
    unsigned char kind;                                 // 0x08  SymKind
    unsigned char flags;                                // 0x09  GlobregFlags
    unsigned char marks;                                // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c
    int priority;                                       // 0x10
    unsigned bitMask;                                   // 0x14  its bit in the words of the block, while it is being split
};
enum SymKind { SYM_GLOBREG = 2 };
enum GlobregFlags { GLOBREG_SPLIT = 2, GLOBREG_NO_EXIT = 0x10 };

class Tuple {
public:
    int field_0;                                        // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d  1: an instruction
    unsigned short field_e;                             // 0x0e
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18  operand: not 0 asks for a store behind it
    unsigned flags2;                                    // 0x1c  OPND_*
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    tagSYM *sym;                                        // 0x24  operand: the variable
    tagSYM *reg;                                        // 0x28  operand: the global register
    int field_2c;                                       // 0x2c
    union {
        Tuple *src;                                     // 0x30  instruction
        unsigned splitMask;                             // 0x30  split point: the registers it splits
    };
    Tuple *dst;                                         // 0x34

    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
};
enum { OP_LOAD = 0x518 };
enum { OPND_REG = 1, TUPLE_SPLIT = 0x1b };
enum { OPND_SUBREG = 0xf, OPND_LAST_USE = 0x4000, OPND_LIVE_OUT = 0x10000, OPND_AIRLOCK = 0x20000 };

struct tagBLOCK {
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
    tagBLOCK *block;                                    // 0x08
};

struct tagFUNC {
    char pad_0[0x48];
    unsigned baseLine;                                  // 0x48
};

struct CContext {
    char pad_8[0xdca8];
    unsigned absoluteLine;                              // 0xdcb0
    char pad_dcb4[8];
    unsigned relativeLine;                              // 0xdcbc
};
struct ThreadBlock {
    int field_0[2];
    CContext context;                                   // 0x08
};
__declspec(thread) ThreadBlock tls_0;

extern const unsigned short g_1001b2f0[];
void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
Tuple *__fastcall CmdInsertExit(tagSYM *sym, tagSYM *reg, Tuple *t);
int __fastcall LiveAtLoopEdges(tagLOOP *loop, unsigned mask);
void __fastcall GrgUpdateLoopRefs(tagLOOP *loop, tagSYM *sym);

// tuple/list_edits.cpp. It never reads its second argument, so the link leaves edx alone at the call.
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// color/lists.cpp. It keeps ecx, and the caller below goes on using it.
__declspec(noinline) int __fastcall UsedAgain(Tuple *t)
{
    tagSYM *reg = t->reg;
    for (t = t->next; t; t = t->next)
        if (t->kind == OPND_REG && t->reg == reg)
            return 1;
    return 0;
}

// The kind of a tuple of the block. The original has it in a register for the test, and so it loads prev again behind it.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}

// The accessors check what they are given with an assertion, which a release build compiles as __assume (blocksplits.cpp).
static __forceinline bool IsReg(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(kind < 32);
    return kind == OPND_REG;
}

static __forceinline tagSYM *VariableOf(Tuple *op)
{
    __assume(op->kind == OPND_REG);
    return op->sym;
}

static __forceinline bool IsSplitGlobreg(tagSYM *reg)
{
    return reg->kind == SYM_GLOBREG && (reg->flags & GLOBREG_SPLIT);
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}

// The line that an error message gives, in the listing and in the source file.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.context.relativeLine = LineOf(t);
    if (LineOf(t))
        tls_0.context.absoluteLine = LineOf(t) + func->baseLine;
}

// The same without the accessor, as in the error branch below: the original reads the line three times in the one and
// twice in the other.
static __forceinline void SetErrorLine(tagFUNC *func, Tuple *t)
{
    tls_0.context.relativeLine = t->line;
    if (t->line)
        tls_0.context.absoluteLine = t->line + func->baseLine;
}

// One instruction of the backward walk; a bit in the three words stands for each register. `live`: read further down
// before it is written; `ended`: its value here does not reach the end of the block; `extra`: its value is wanted in
// memory further down.
static __forceinline void FlagInstr(tagFUNC *func, tagBLOCK *block, Tuple *t,
                                    unsigned &live, unsigned &ended, unsigned &extra)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (!IsReg(u))
            continue;
        tagSYM *reg = u->reg;
        if (!IsSplitGlobreg(reg))
            continue;
        unsigned mask = reg->bitMask;
        if (u->prev && !(reg->flags & GLOBREG_NO_EXIT) && (extra & mask)) {
            u->prev = 0;
            SetLine(func, t);
            Tuple *save = CmdInsertExit(u->sym, reg, t);
            if (!(ended & mask))
                save->src->flags2 |= OPND_LIVE_OUT;
            else
                save->src->flags2 &= ~OPND_LIVE_OUT;
            if (live & mask)
                save->src->flags2 &= ~OPND_LAST_USE;
            else
                save->src->flags2 |= OPND_LAST_USE;
        }
        extra &= ~mask;
        if (block->loop && !LiveAtLoopEdges(block->loop, mask))
            GrgUpdateLoopRefs(block->loop, u->sym);

        unsigned flags2 = u->flags2;
        if (flags2 & OPND_SUBREG) {
            if (!(ended & mask))
                flags2 |= OPND_LIVE_OUT;
            else
                flags2 &= ~OPND_LIVE_OUT;
            live &= ~mask;
        } else {
            if (live & mask) {
                live &= ~mask;
            } else {
                if (t->opcode == OP_LOAD) {             // nothing reads what it loads
                    ended |= mask;
                    Tuple::Remove(t, 0);
                    return;
                }
                if (!u->prev && u->type.Size() == VariableOf(u)->type.Size()) {
                    if (!(flags2 & OPND_AIRLOCK)) {
                        SetErrorLine(func, t);
                        assert(g_1001b2f0, 0x25b);
                    }
                    assert(g_1001b2f0, 0x1ac);
                }
            }
            if (!(ended & mask)) {
                ended |= mask;
                flags2 |= OPND_LIVE_OUT;
            } else {
                flags2 &= ~OPND_LIVE_OUT;
            }
        }
        u->flags2 = flags2;
    }

    unsigned used = live;
    for (Tuple *u = t->src; u; u = u->next) {
        if (!IsReg(u))
            continue;
        tagSYM *reg = u->reg;
        if (!IsSplitGlobreg(reg))
            continue;
        unsigned mask = reg->bitMask;
        if (!(ended & mask))
            u->flags2 |= OPND_LIVE_OUT;
        else
            u->flags2 &= ~OPND_LIVE_OUT;
        unsigned flags2 = u->flags2;
        if (flags2 & OPND_LAST_USE)
            extra &= ~mask;
        if (!(used & mask) && !UsedAgain(u)) {
            flags2 |= OPND_LAST_USE;
            used |= mask;
        } else {
            flags2 &= ~OPND_LAST_USE;
        }
        u->flags2 = flags2;
    }
    live = used;
}

// @ 0x101b8990 open 97% regalloc: with `speed off; reg _t$1 edi; prio _live$1 32` 68 of 71 blocks agree, registers included. Left: the original loads live at the join behind the two operand loops, ours keeps it in ebx there, stores it before the second loop and loads it after Remove
void __fastcall FlagSplitAppears(tagFUNC *func, tagCOBLOCKLIST *list)
{
    for (; list; list = list->next) {
        tagBLOCK *block = list->block;
        unsigned live = block->liveOut;
        unsigned extra = block->extraUse;
        unsigned ended = ~live;
        Tuple *prev;
        for (Tuple *t = block->last; t != block->first; t = prev) {
            prev = t->prev;
            if (t->flags & 1) {
                FlagInstr(func, block, t, live, ended, extra);
            } else if (KindOf(t) == TUPLE_SPLIT) {
                    live &= ~t->splitMask;
                    ended |= t->splitMask;
                    extra |= t->splitMask;
            }
        }
    }
}
