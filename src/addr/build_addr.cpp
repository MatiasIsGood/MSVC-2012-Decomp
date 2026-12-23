// build: ltcg /O2
// BuildAddr: folds the chain of additions, subtractions, multiplications and copies that computes an address into
// one x86 addressing expression, base + index * scale + offset. The result either replaces the operand `ref` of the
// instruction `t`, or turns `t` itself into the cheapest instruction that computes it.

#include "accessors.h"
struct tagSYM;
struct SymInfo {
    char field_0[0x10];
    int field_10;
};

class Tuple;

struct tagSYM {
    char field_0[0xc];
    SymInfo *info;              // 0x0c
    char field_10[8];
    Tuple *def;                 // 0x18
    char field_1c[0x28];
    int field_44;
};

struct RegInfo {
    char field_0[8];
    unsigned char field_8;
};

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size;                    // bits 0..11: the size in bytes
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return size & 0xfff; }
};

// The bits of an operand's flags word (0x1c) that this function touches.
struct OperandBits {
    unsigned scale : 4;         // log2 of the index's scale
    unsigned field_4 : 2;
    unsigned field_6 : 1;
    unsigned field_7 : 1;
    unsigned field_8 : 1;
    unsigned field_9 : 1;
    unsigned segment : 3;
    unsigned field_13 : 1;
};

// Operand kinds.
enum {
    KIND_REG = 1,
    KIND_SYM = 3,
    KIND_MEM = 6,
    KIND_CONST = 7,
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned short field_e;
    TupleType type;
    int field_14;
    Tuple *prev;
    OperandBits bits;           // 0x1c
    int field_20;
    tagSYM *sym;                // 0x24
    union {
        __int64 value;          // 0x28: an integer constant
        struct {
            RegInfo *reg;       // 0x28
            int field_2c;
        };
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int offset;                 // 0x38
    unsigned char field_3c;

    static int HasVolatile(Tuple *t);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int how);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void SwapSrcs(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *base, Tuple *index,
                            unsigned int n, unsigned char info);
    static Tuple *MakeEa(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *base, Tuple *index);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The part of the thread's data that is reached here.
struct ThreadState {
    char field_8[0xdcf4 - 0x8];
    int field_dcf4;
    char field_dcf8[0x115b0 - 0xdcf8];
    int field_115b0;
    char field_115b4[0x123f4 - 0x115b4];
    int field_123f4;
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;
};
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State() { ThreadState *state = &tls_0.state; __assume(state != 0); return state; }

extern TupleType g_103fa5ac;
extern TupleType g_103fa5b0;

void LoadIndirs(Tuple *t);
int ItfPartialInterf(Tuple *, Tuple *);
int AdrUsedInAdr(Tuple *t);
int DefBetween(Tuple *def, Tuple *start, Tuple *end);
void AddrFixOffset(__int64 offset, Tuple *operand, Tuple *t);
unsigned long MapOpcode(unsigned long op);
unsigned char SymCheckEquiv(tagSYM *sym, long off);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
void SymSetSyDef(tagSYM *sym, Tuple *def);

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(next)
CHECKED_READ(value)
CHECKED_READ(reg)
CHECKED_READ(field_115b0)

// Every kind is a bit number of the masks below.
static __forceinline unsigned char Kind(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x1f);
    return kind;
}
static __forceinline unsigned Segment(const Tuple *t)
{
    unsigned value = t->bits.segment;
    __assume(value < 8);
    return value;
}
static __forceinline unsigned Field8(const Tuple *t)
{
    unsigned value = t->bits.field_8;
    __assume(value < 2);
    return value;
}
static __forceinline unsigned Field13(const Tuple *t)
{
    unsigned value = t->bits.field_13;
    __assume(value < 2);
    return value;
}
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Kind(t)) & 6;
    __assume((unsigned)mask <= 6);
    return mask;
}
static __forceinline int IsSymKind(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x18;
    __assume((unsigned)mask <= 0x18);
    return mask;
}
static __forceinline int IsConstKind(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x180;
    __assume((unsigned)mask <= 0x180);
    return mask;
}

// Is the operand a register with a single definition?
#define HAS_DEF(t) (IsReg(t) && Read_sym(t)->def)
#define FITS_INT32(v) ((v) >= -2147483647 - 1 && (v) <= 2147483647)
#define SCALE_LOG(scale) ((unsigned char)((scale) < 8 ? (scale) >> 1 : 3))

#define SET_OFFSET(operand, value, t)                  \
    if (FITS_INT32(value))                             \
        (operand)->offset = (int)(value);              \
    else                                               \
        AddrFixOffset(value, operand, t)

static __forceinline int AnyVolatile(Tuple *list)
{
    for (; list; list = list->next)
        if (Tuple::HasVolatile(list))
            return 1;
    return 0;
}

// The source of `a` becomes part of the address; `a` itself goes, unless it is the instruction being rewritten.
#define DETACH_SOURCES(a, t)                           \
    (a)->src = 0;                                      \
    if ((a) != (t))                                    \
        Tuple::Remove(a, 0)

// a = x * factor: x becomes the index.
#define FOLD_SCALED(factor)                            \
    if (fromBase) {                                    \
        if (scale != 1 && index)                       \
            break;                                     \
        LoadIndirs(a);                                 \
        scale = (factor);                              \
        if (base)                                      \
            Tuple::Free(base);                         \
        base = index;                                  \
        index = a->src;                                \
        Tuple::Free(index->next);                      \
        index->next = 0;                               \
        DETACH_SOURCES(a, t);                          \
        changed = 1;                                   \
        if (index->sym->def)                           \
            fromBase = 0;                              \
    } else {                                           \
        if (scale != 1)                                \
            break;                                     \
        LoadIndirs(a);                                 \
        scale = (factor);                              \
        Tuple::Free(index);                            \
        index = a->src;                                \
        Tuple::Free(index->next);                      \
        index->next = 0;                               \
        a->src = 0;                                    \
        Tuple::Remove(a, 0);                           \
        changed = 1;                                   \
        if (!index->sym->def)                          \
            fromBase = 1;                              \
    }                                                  \
    folded = 1

// The bodies of two callees: the compiler then leaves out the arguments that they do not read.
__declspec(noinline) int AdrKilledBetween(Tuple *address, Tuple *start, Tuple *end, tagSYM *)
{
    for (Tuple *t = start->next; t != end; t = t->next) {
        if (t->flags & 1) {
            Tuple *dst = t->dst;
            if (!dst)
                continue;
            int enabled = tls_0.state.field_dcf4;
            do {
                if (!enabled || FWvmSafe.value || ItfPartialInterf(dst, address))
                    return 1;
                dst = dst->next;
            } while (dst);
        }
    }
    return 0;
}

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// @ 0x10062950 open 90% regalloc: with a measured profile and three choices of the allocation order (fromBase before index and changed) 309 of 405 blocks have the original's instructions; still left are kind and constant reads that are kept apart there, the registers of the 0x4ff case, and return tails that are merged differently
void BuildAddr(Tuple *t, Tuple *a, Tuple *ref, __int64 offset,
               Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *))
{
    Tuple *base = 0;
    Tuple *index = 0;
    Tuple *lastBaseDef = 0;
    Tuple *lastIndexDef = 0;
    int scale = 1;
    int fromBase = 1;           // whether `a` defines the base or the index
    int changed = 0;
    unsigned refSize = 0;
    int haveDataAddr = 0;       // a data symbol's address is already the base

    if (t->opcode == 0x114)
        return;
    if (ref)
        refSize = ref->type.Size();
    unsigned size = a->type.Size();

    for (;;) {
        if (AnyVolatile(a->src))
            break;

        int folded = 0;
        Tuple *src;
        Tuple *constant;
        switch (a->opcode) {
        case 0x510:             // copy
            if (a == t)
                break;
            switch (a->src->kind) {
            case 1:
            case 2:
                if (fromBase) {
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    Tuple::Free(index);
                    index = a->src;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                a->src = 0;
                Tuple::Remove(a, 0);
                changed = 1;
                folded = 1;
                break;
            case KIND_SYM:
                if (a->src->opcode != 0x4fc || haveDataAddr)
                    break;
                if (fromBase) {
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                } else {
                    if (scale != 1)
                        break;
                    Tuple::Free(index);
                    index = a->src;
                }
                a->src = 0;
                Tuple::Remove(a, 0);
                haveDataAddr = 1;
                changed = 1;
                break;
            case KIND_CONST:
                if (fromBase) {
                    if (base) {
                        Tuple::Free(base);
                        base = 0;
                    }
                    offset += a->src->value;
                    fromBase = 0;
                } else {
                    Tuple::Free(index);
                    index = 0;
                    offset += scale * Read_value(a->src);
                    fromBase = 1;
                }
                Tuple::Remove(a, 0);
                changed = 1;
                folded = 1;
                break;
            }
            break;

        case 0x52c: {           // add
            int pair = 0;       // two registers: regroup them with the base and the index
            int fromMemory = 0;
            switch (a->src->kind) {
            case KIND_MEM:
                fromMemory = 1;
            case 1:
            case 2:
                switch (Kind(a->src->next)) {
                case KIND_CONST:
                    LoadIndirs(a);
                    src = a->src;
                    if (fromBase) {
                        offset += src->next->value;
                        if (base)
                            Tuple::Free(base);
                        base = a->src;
                        Tuple::Free(base->next);
                        base->next = 0;
                        DETACH_SOURCES(a, t);
                        changed = 1;
                        if (!base->sym->def)
                            fromBase = 0;
                    } else {
                        index = a->src;
                        offset += scale * Read_value(index->next);
                        Tuple::Free(index->next);
                        index->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                        changed = 1;
                        if (!index->sym->def)
                            fromBase = 1;
                    }
                    folded = 1;
                    break;
                case KIND_REG:
                    if (fromMemory) {
                        Tuple *dst = a->dst;
                        if (HAS_DEF(dst)) {
                            Tuple *leaf;
                            Tuple *use = Tuple::FindUse(a, &leaf);
                            if (use) {
                                if (use->opcode == 0x510 || use->opcode == 0x528 || use->opcode == 0x53d)
                                    Tuple::SwapSrcs(a);
                                else if (use->opcode == 0x50d && Kind(use->src) == KIND_REG)
                                    Tuple::SwapSrcs(a);
                            }
                        }
                    }
                case 2:
                case KIND_MEM:
                    if (fromBase) {
                        if (index) {
                            pair = 1;
                            break;
                        }
                        LoadIndirs(a);
                        if (base)
                            Tuple::Free(base);
                        base = a->src;
                        index = base->next;
                        base->next = 0;
                        DETACH_SOURCES(a, t);
                        changed = 1;
                        if (!base->sym->def)
                            fromBase = 0;
                        folded = 1;
                    } else {
                        if (base) {
                            pair = 1;
                            break;
                        }
                        if (scale != 1)
                            break;
                        LoadIndirs(a);
                        base = a->src;
                        Tuple::Free(index);
                        index = a->src->next;
                        base->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                        changed = 1;
                        if (!index->sym->def)
                            fromBase = 1;
                        folded = 1;
                    }
                    break;
                case KIND_SYM:
                    if (fromBase) {
                        if (a->src->next->opcode != 0x4fc || index || haveDataAddr) {
                            pair = 1;
                            break;
                        }
                        LoadIndirs(a);
                        if (base)
                            Tuple::Free(base);
                        index = a->src;
                        base = index->next;
                        index->next = 0;
                        DETACH_SOURCES(a, t);
                        fromBase = 0;
                    } else {
                        if (scale != 1 || a->src->next->opcode != 0x4fc || base) {
                            pair = 1;
                            break;
                        }
                        if (haveDataAddr)
                            break;
                        LoadIndirs(a);
                        base = a->src->next;
                        Tuple::Free(index);
                        index = a->src;
                        index->next = 0;
                        a->src = 0;
                        Tuple::Remove(a, 0);
                    }
                    changed = 1;
                    haveDataAddr = 1;
                    folded = 1;
                    break;
                }
                break;

            case KIND_SYM:
                if (IsReg(a->src->next) || Kind(Read_next(a->src)) == KIND_MEM) {
                    if (!fromBase || a->src->opcode != 0x4fc || index || haveDataAddr) {
                        pair = 1;
                        break;
                    }
                    LoadIndirs(a);
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    index = base->next;
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                } else {
                    if (Kind(Read_next(a->src)) != KIND_CONST)
                        break;
                    if (a->src->opcode != 0x4fc || haveDataAddr || !fromBase) {
                        pair = 1;
                        break;
                    }
                    offset += a->src->next->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    Tuple::Free(base->next);
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                }
                fromBase = 0;
                changed = 1;
                haveDataAddr = 1;
                folded = 1;
                break;

            case KIND_CONST:
                if (!IsReg(a->src->next) && Kind(Read_next(a->src)) != KIND_MEM)
                    break;
                LoadIndirs(a);
                constant = a->src;
                if (fromBase) {
                    offset += constant->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src->next;
                    Tuple::Free(a->src);
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset += scale * Read_value(constant);
                    Tuple::Free(index);
                    index = a->src->next;
                    a->src->next = 0;
                    Tuple::Remove(a, 0);
                    changed = 1;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                folded = 1;
                break;
            }

            if (pair && base && index) {
                Tuple *first = a->src;
                if (HAS_DEF(first) && HAS_DEF(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (HAS_DEF(index))
                            break;
                        if (!IsConstKind(index) && !IsSymKind(index) && AdrKilledBetween(index, a, t, 0))
                            break;
                        Tuple *other = index;
                        index = base;
                        base = first;
                        other->next = first->next;
                        a->src = other;
                        base->next = 0;
                    } else {
                        if (HAS_DEF(base))
                            break;
                        if (!IsConstKind(base) && !IsSymKind(base) && AdrKilledBetween(base, a, t, 0))
                            break;
                        Tuple *other = index;
                        index = first->next;
                        first->next = base;
                        base = other;
                    }
                    folded = 1;
                } else if (HAS_DEF(first) || HAS_DEF(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (!HAS_DEF(index) || lastIndexDef != index->sym->def || DefBetween(lastIndexDef, a, t))
                            break;
                        Tuple *other = index;
                        if (HAS_DEF(first)) {
                            other->next = first->next;
                            a->src = other;
                            first->next = 0;
                            index = first;
                        } else {
                            Tuple *second = first->next;
                            other->next = second->next;
                            second->next = 0;
                            a->src->next = other;
                            index = second;
                        }
                        fromBase = 0;
                    } else {
                        if (!HAS_DEF(base) || lastBaseDef != base->sym->def || DefBetween(lastBaseDef, a, t))
                            break;
                        Tuple *other = base;
                        if (HAS_DEF(first)) {
                            other->next = first->next;
                            a->src = other;
                            base = first;
                            first->next = 0;
                        } else {
                            Tuple *second = first->next;
                            other->next = second->next;
                            second->next = 0;
                            a->src->next = other;
                            base = second;
                        }
                        fromBase = 1;
                    }
                    folded = 1;
                }
            }
            break;
        }

        case 0x52d:             // subtract
            if (Kind(a->src->next) == KIND_CONST && (IsReg(a->src) || a->src->kind == KIND_MEM)) {
                LoadIndirs(a);
                constant = a->src->next;
                if (fromBase) {
                    offset -= constant->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    Tuple::Free(base->next);
                    base->next = 0;
                    DETACH_SOURCES(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset -= scale * Read_value(constant);
                    Tuple::Free(index);
                    index = a->src;
                    Tuple::Free(index->next);
                    index->next = 0;
                    a->src = 0;
                    Tuple::Remove(a, 0);
                    changed = 1;
                    if (!index->sym->def)
                        fromBase = 1;
                }
                folded = 1;
            }
            break;

        case 0x52e:             // multiply
            if (Kind(a->src->next) == KIND_CONST && (IsReg(a->src) || a->src->kind == KIND_MEM)) {
                __int64 factor = Read_next(a->src)->value;
                if (factor != 1 && factor != 2 && factor != 4 && factor != 8)
                    break;
                if (State()->field_123f4 && a->src->next->type.Size() > 4)
                    break;
                FOLD_SCALED((int)factor);
            }
            break;

        case 0x530:             // shift left
            if (Kind(a->src->next) == KIND_CONST) {
                if (State()->field_123f4 && FWvmSafe.value)
                    break;
                if (!IsReg(a->src) && Read_kind(a->src) != KIND_MEM)
                    break;
                __int64 shift = a->src->next->value;
                if (shift != 1 && shift != 2 && shift != 3)
                    break;
                FOLD_SCALED(1 << (int)shift);
            }
            break;
        }
        if (!folded)
            fromBase ^= 1;

        // go on with the instruction that defines the base or the index
        if (fromBase) {
            if (!base || !base->sym->def)
                break;
            Tuple *def = Read_def(base->sym);
            if (def == lastBaseDef || def->type.Size() != size)
                break;
            lastBaseDef = def;
            a = def;
        } else {
            if (!index || !index->sym->def)
                break;
            Tuple *def = Read_def(index->sym);
            if (def == lastIndexDef || def->type.Size() != size)
                break;
            lastIndexDef = def;
            a = def;
        }
    }

    unsigned long op;
    if (base) {
        base->bits.field_6 = 0;
        base->next = 0;
        if (base->kind == KIND_SYM) {
            if (index) {
                index->bits.field_6 = 0;
                index->next = 0;
                op = 0x500;             // symbol + index * scale
            } else {
                op = 0x4fc;             // symbol
            }
        } else if (index) {
            index->bits.field_6 = 0;
            index->next = 0;
            op = 0x4ff;                 // base + index * scale
        } else {
            op = 0x4fe;                 // base
        }
    } else if (index) {
        index->bits.field_6 = 0;
        index->next = 0;
        if (scale > 1) {
            op = 0x501;                 // index * scale
        } else {
            base = index;
            index = 0;
            op = 0x4fe;
        }
    } else {
        op = 0x4f7;                     // a constant
    }
    if (!changed)
        return;

    if (ref) {
        switch (op) {
        case 0x4f7:
            if (FITS_INT32(offset)) {
                ref->src->bits.field_7 = 0;
                Tuple::RemoveSrc(t, ref->src);
                ref->src = 0;
                ref->offset = (int)offset;
                ref->opcode = MapOpcode(0x504);
            } else {
                Tuple *reg = ref->src;
                Tuple *value = Tuple::MakeIntConst(reg->type, offset);
                Tuple *load = Tuple::MakeUnary(0x13b, reg->type, reg, value, Tuple::InsertBefore, t);
                tagSYM *sym = reg->sym;
                if (sym->info->field_10)
                    SymSetSyDef(sym, load);
                else
                    sym->def = load;
            }
            break;
        case 0x4fc:
            if (SymCheckEquiv(base->sym, (long)offset)) {
                tagSYM *sym = SymMakeEquiv(base->sym, ref->type, refSize, (long)offset);
                Tuple *operand = Tuple::MakeSym(0x4fc, ref->type, sym);
                operand->bits.field_13 = Field13(ref);
                operand->bits.field_8 = Field8(ref);
                replace(t, ref, operand);
                Tuple::Free(base);
            } else {
                Tuple *value = Tuple::MakeIntConst(g_103fa5ac, offset);
                ref->src->sym->def = Tuple::MakeBinary(0x52c, g_103fa5ac, ref->src, base, value,
                                                       Tuple::InsertBefore, t);
            }
            break;
        case 0x4fe: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x4fe, ref->type, 0, 0, base, 0, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.segment = Segment(ref);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            break;
        }
        case 0x4ff:
            if (scale > 1 || base->kind == KIND_REG || index->kind == KIND_REG) {
                unsigned char info = ref->field_3c;
                Tuple *operand = Tuple::MakeIndir(0x4ff, ref->type, 0, 0, base, index, (unsigned)ref->reg,
                                                  info);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                operand->bits.segment = Segment(ref);
                operand->bits.field_13 = Field13(ref);
                operand->bits.field_8 = Field8(ref);
                replace(t, ref, operand);
            } else {
                ref->src->sym->def = Tuple::MakeBinary(3, base->type, ref->src, base, index,
                                                       Tuple::InsertBefore, t);
                if (FITS_INT32(offset)) {
                    ref->offset = (int)offset;
                } else {
                    ref->offset = 0;
                    AddrFixOffset(offset, ref, t);
                }
            }
            break;
        case 0x500: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x500, ref->type, base->sym, 0, 0, index, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.scale = SCALE_LOG(scale);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            Tuple::Free(base);
            break;
        }
        case 0x501: {
            unsigned char info = ref->field_3c;
            Tuple *operand = Tuple::MakeIndir(0x501, ref->type, 0, 0, 0, index, (unsigned)ref->reg,
                                              info);
            SET_OFFSET(operand, offset, t);
            operand->bits.scale = SCALE_LOG(scale);
            operand->bits.segment = Segment(ref);
            operand->bits.field_13 = Field13(ref);
            operand->bits.field_8 = Field8(ref);
            replace(t, ref, operand);
            break;
        }
        default:
            __assume(0);
        }
    } else {
        switch (op) {
        case 0x4f7:
            t->opcode = MapOpcode(0x13b);
            Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            break;
        case 0x4fc:
            t->opcode = MapOpcode(0x114);
            if (offset == 0) {
                Tuple::AppendSrc(t, base);
            } else if (SymCheckEquiv(base->sym, (long)offset)) {
                tagSYM *sym = SymMakeEquiv(base->sym, g_103fa5b0, base->type.Size(), (long)offset);
                Tuple::AppendSrc(t, Tuple::ChangeLeafType(Tuple::MakeDataAddr(0x4fc, sym), base->type));
                Tuple::Free(base);
            } else {
                t->opcode = MapOpcode(0x52c);
                Tuple::AppendSrc(t, base);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            }
            break;
        case 0x4fe:
            if (offset == 0) {
                t->opcode = MapOpcode(0x13b);
                Tuple::AppendSrc(t, base);
            } else if ((HAS_DEF(t->dst) && (base->kind != KIND_REG || base->sym->def))
                       || (base->kind == KIND_REG && base->sym == t->dst->sym)) {
                Tuple::AppendSrc(t, base);
                if (offset > 0) {
                    t->opcode = MapOpcode(3);
                } else {
                    t->opcode = MapOpcode(0x29e);
                    offset = -offset;
                }
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, offset));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple::AppendSrc(t, Tuple::MakeEa(0x4fe, t->type, 0, 0, base, 0));
                SET_OFFSET(t->src, offset, t);
            }
            break;
        case 0x4ff: {
            Tuple *dst;
            if (scale <= 1 && !(!tls_0.state.field_115b0 && offset != 0)
                && !(Read_field_115b0(&tls_0.state) && !FITS_INT32(offset))
                && (dst = t->dst, HAS_DEF(dst) || base->kind == KIND_REG || base->sym != dst->sym)
                && !(base->kind == KIND_REG && index->kind == KIND_REG && dst->kind == KIND_REG
                     && ((dst->reg && Read_reg(dst)->field_8 == 2) || (base->reg && Read_reg(base)->field_8 == 2))
                     && base->sym != dst->sym)) {
                // a plain add
                if (offset != 0)
                    base = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(t->type, offset),
                                                Tuple::InsertBefore, t)->dst;
                t->opcode = MapOpcode(3);
                Tuple::AppendSrc(t, base);
                Tuple::AppendSrc(t, index);
                if (HAS_DEF(index)) {
                    Tuple *def = Read_def(index->sym);
                    if (def->opcode == 0x13b) {
                        Tuple::ReplaceSrc(t, index, def->src);
                        Tuple::Remove(def, 0);
                    }
                }
            } else if (State()->field_115b0 && offset != 0 && FITS_INT32(offset)) {
                Tuple *operand;
                if (scale == 1) {
                    operand = Tuple::MakeEa(0x4fe, t->type, 0, (long)offset, index, 0);
                } else {
                    operand = Tuple::MakeEa(0x501, t->type, 0, (long)offset, 0, index);
                    operand->bits.scale = SCALE_LOG(scale);
                }
                Tuple *part = Tuple::MakeTmpUnary(0x114, t->type, operand, Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple::AppendSrc(t, Tuple::MakeEa(0x4ff, t->type, 0, 0, base, part->dst));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, base, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        }
        case 0x500:
            if (State()->field_115b0 && FITS_INT32(offset)) {
                Tuple *part;
                if (offset == 0)
                    part = Tuple::MakeTmpUnary(0x114, t->type, base, Tuple::InsertBefore, t);
                else
                    part = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(g_103fa5ac, offset),
                                                Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, part->dst, index);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x500, t->type, base->sym, 0, 0, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
                Tuple::Free(base);
            }
            break;
        case 0x501: {
            Tuple *dst;
            if (offset == 0
                && (dst = t->dst,
                    (HAS_DEF(dst) && (index->kind != KIND_REG || index->sym->def) && !AdrUsedInAdr(t))
                    || (index->kind == KIND_REG && index->sym == t->dst->sym))
                && !index->sym->field_44) {
                t->opcode = MapOpcode(0x288);
                Tuple::AppendSrc(t, index);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, SCALE_LOG(scale)));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x501, t->type, 0, 0, 0, index);
                SET_OFFSET(operand, offset, t);
                operand->bits.scale = SCALE_LOG(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        }
        default:
            __assume(0);
        }
    }
}
