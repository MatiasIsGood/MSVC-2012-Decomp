// build: /Ot
// BuildAddr: folds the chain of additions, subtractions, multiplications and copies that computes an address into
// one x86 addressing expression, base + index * scale + offset. The result either replaces the operand `ref` of the
// instruction `t`, or turns `t` itself into the cheapest instruction that computes it.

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
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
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
                            unsigned int n, unsigned char cc);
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
extern __declspec(thread) int tls_115b0;
extern __declspec(thread) int tls_123f4;
extern TupleType g_103fa5ac;
extern TupleType g_103fa5b0;

void LoadIndirs(Tuple *t);
int AdrKilledBetween(Tuple *address, Tuple *start, Tuple *end, tagSYM *sym);
int AdrUsedInAdr(Tuple *t);
int DefBetween(Tuple *def, Tuple *start, Tuple *end);
void AddrFixOffset(__int64 offset, Tuple *operand, Tuple *t);
unsigned long MapOpcode(unsigned long op);
unsigned char SymCheckEquiv(tagSYM *sym, long off);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
void SymSetSyDef(tagSYM *sym, Tuple *def);

static __forceinline unsigned char Kind(const Tuple *t) { return t->kind; }
static __forceinline int IsReg(const Tuple *t) { return (1 << t->kind) & 6; }
static __forceinline int IsSymKind(const Tuple *t) { return (1 << t->kind) & 0x18; }
static __forceinline int IsConstKind(const Tuple *t) { return (1 << t->kind) & 0x180; }
static __forceinline int HasDef(const Tuple *t) { return IsReg(t) && t->sym->def; }
static __forceinline int FitsInt32(__int64 v) { return v >= -2147483647 - 1 && v <= 2147483647; }
static __forceinline unsigned char ScaleLog(int scale) { return scale < 8 ? scale >> 1 : 3; }

static __forceinline void SetOffset(Tuple *operand, __int64 offset, Tuple *t)
{
    if (FitsInt32(offset))
        operand->offset = (int)offset;
    else
        AddrFixOffset(offset, operand, t);
}

// The source of `a` becomes part of the address; `a` itself goes, unless it is the instruction being rewritten.
static __forceinline void DetachSources(Tuple *a, Tuple *t)
{
    a->src = 0;
    if (a != t)
        Tuple::Remove(a, 0);
}

// a = x * factor: x becomes the index.
static __forceinline int FoldScaled(Tuple *a, Tuple *t, int factor, Tuple *&base, Tuple *&index, int &scale,
                                    int &fromBase, int &changed)
{
    if (fromBase) {
        if (scale != 1 && index)
            return 0;
        LoadIndirs(a);
        scale = factor;
        if (base)
            Tuple::Free(base);
        base = index;
        index = a->src;
        Tuple::Free(index->next);
        index->next = 0;
        DetachSources(a, t);
        changed = 1;
        if (index->sym->def)
            fromBase = 0;
    } else {
        if (scale != 1)
            return 0;
        LoadIndirs(a);
        scale = factor;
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
    return 1;
}

// @ 0x10062950 open 85% layout: compiled with a profile (block order, duplicated returns, which tails are merged, registers and slots differ); the original tests register kinds with and eax,6 and passes no second argument to Tuple::Remove; the fourth argument of AdrKilledBetween is passed as 0 here, the original pushes a leftover register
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
        Tuple *s;
        for (s = a->src; s; s = s->next)
            if (Tuple::HasVolatile(s))
                break;
        if (s)
            break;

        int folded = 0;
        switch (a->opcode) {
        case 0x510:             // copy
            if (a == t)
                break;
            switch (Kind(a->src)) {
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
                    offset += scale * a->src->value;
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
            switch (Kind(a->src)) {
            case KIND_MEM:
                fromMemory = 1;
            case 1:
            case 2:
                switch (Kind(a->src->next)) {
                case KIND_CONST:
                    LoadIndirs(a);
                    if (fromBase) {
                        offset += a->src->next->value;
                        if (base)
                            Tuple::Free(base);
                        base = a->src;
                        Tuple::Free(base->next);
                        base->next = 0;
                        DetachSources(a, t);
                        changed = 1;
                        if (!base->sym->def)
                            fromBase = 0;
                    } else {
                        index = a->src;
                        offset += scale * index->next->value;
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
                        if (HasDef(dst)) {
                            Tuple *leaf;
                            Tuple *use = Tuple::FindUse(a, &leaf);
                            if (use) {
                                switch (use->opcode) {
                                case 0x510:
                                case 0x528:
                                case 0x53d:
                                    Tuple::SwapSrcs(a);
                                    break;
                                case 0x50d:
                                    if (use->src->kind == KIND_REG)
                                        Tuple::SwapSrcs(a);
                                    break;
                                }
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
                        DetachSources(a, t);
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
                        DetachSources(a, t);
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
                if (IsReg(a->src->next) || Kind(a->src->next) == KIND_MEM) {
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
                    DetachSources(a, t);
                } else {
                    if (Kind(a->src->next) != KIND_CONST)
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
                    DetachSources(a, t);
                }
                fromBase = 0;
                changed = 1;
                haveDataAddr = 1;
                folded = 1;
                break;

            case KIND_CONST:
                if (!IsReg(a->src->next) && Kind(a->src->next) != KIND_MEM)
                    break;
                LoadIndirs(a);
                if (fromBase) {
                    offset += a->src->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src->next;
                    Tuple::Free(a->src);
                    DetachSources(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset += scale * a->src->value;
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
                if (HasDef(first) && HasDef(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (HasDef(index))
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
                        if (HasDef(base))
                            break;
                        if (!IsConstKind(base) && !IsSymKind(base) && AdrKilledBetween(base, a, t, 0))
                            break;
                        Tuple *other = index;
                        index = first->next;
                        first->next = base;
                        base = other;
                    }
                    folded = 1;
                } else if (HasDef(first) || HasDef(first->next)) {
                    if (scale != 1)
                        break;
                    if (fromBase) {
                        if (!HasDef(index) || lastIndexDef != index->sym->def || DefBetween(lastIndexDef, a, t))
                            break;
                        Tuple *other = index;
                        if (HasDef(first)) {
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
                        if (!HasDef(base) || lastBaseDef != base->sym->def || DefBetween(lastBaseDef, a, t))
                            break;
                        Tuple *other = base;
                        if (HasDef(first)) {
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
                if (fromBase) {
                    offset -= a->src->next->value;
                    if (base)
                        Tuple::Free(base);
                    base = a->src;
                    Tuple::Free(base->next);
                    base->next = 0;
                    DetachSources(a, t);
                    changed = 1;
                    if (!base->sym->def)
                        fromBase = 0;
                } else {
                    offset -= scale * a->src->next->value;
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
                __int64 factor = a->src->next->value;
                if (factor != 1 && factor != 2 && factor != 4 && factor != 8)
                    break;
                if (tls_123f4 && (unsigned short)a->src->next->type.Size() > 4)
                    break;
                folded = FoldScaled(a, t, (int)factor, base, index, scale, fromBase, changed);
            }
            break;

        case 0x530:             // shift left
            if (Kind(a->src->next) == KIND_CONST) {
                if (tls_123f4 && FWvmSafe.value)
                    break;
                if (!IsReg(a->src) && a->src->kind != KIND_MEM)
                    break;
                __int64 shift = a->src->next->value;
                if (shift != 1 && shift != 2 && shift != 3)
                    break;
                folded = FoldScaled(a, t, 1 << (int)shift, base, index, scale, fromBase, changed);
            }
            break;
        }
        if (!folded)
            fromBase = !fromBase;

        // go on with the instruction that defines the base or the index
        if (fromBase) {
            if (!base)
                break;
            Tuple *def = base->sym->def;
            if (!def || def == lastBaseDef || def->type.Size() != size)
                break;
            lastBaseDef = def;
            a = def;
        } else {
            if (!index)
                break;
            Tuple *def = index->sym->def;
            if (!def || def == lastIndexDef || def->type.Size() != size)
                break;
            lastIndexDef = def;
            a = def;
        }
    }

    unsigned long op = 0x4f7;           // a constant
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
    }
    if (!changed)
        return;

    if (ref) {
        switch (op) {
        case 0x4f7:
            if (FitsInt32(offset)) {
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
                operand->bits.field_13 = ref->bits.field_13;
                operand->bits.field_8 = ref->bits.field_8;
                replace(t, ref, operand);
                Tuple::Free(base);
            } else {
                Tuple *value = Tuple::MakeIntConst(g_103fa5ac, offset);
                ref->src->sym->def = Tuple::MakeBinary(0x52c, g_103fa5ac, ref->src, base, value,
                                                       Tuple::InsertBefore, t);
            }
            break;
        case 0x4fe: {
            Tuple *operand = Tuple::MakeIndir(0x4fe, ref->type, 0, 0, base, 0, (unsigned)ref->reg,
                                              ref->field_3c);
            SetOffset(operand, offset, t);
            operand->bits.segment = ref->bits.segment;
            operand->bits.field_13 = ref->bits.field_13;
            operand->bits.field_8 = ref->bits.field_8;
            replace(t, ref, operand);
            break;
        }
        case 0x4ff:
            if (scale > 1 || base->kind == KIND_REG || index->kind == KIND_REG) {
                Tuple *operand = Tuple::MakeIndir(0x4ff, ref->type, 0, 0, base, index, (unsigned)ref->reg,
                                                  ref->field_3c);
                SetOffset(operand, offset, t);
                operand->bits.scale = ScaleLog(scale);
                operand->bits.segment = ref->bits.segment;
                operand->bits.field_13 = ref->bits.field_13;
                operand->bits.field_8 = ref->bits.field_8;
                replace(t, ref, operand);
            } else {
                ref->src->sym->def = Tuple::MakeBinary(3, base->type, ref->src, base, index,
                                                       Tuple::InsertBefore, t);
                if (FitsInt32(offset)) {
                    ref->offset = (int)offset;
                } else {
                    ref->offset = 0;
                    AddrFixOffset(offset, ref, t);
                }
            }
            break;
        case 0x500: {
            Tuple *operand = Tuple::MakeIndir(0x500, ref->type, base->sym, 0, 0, index, (unsigned)ref->reg,
                                              ref->field_3c);
            SetOffset(operand, offset, t);
            operand->bits.scale = ScaleLog(scale);
            operand->bits.field_13 = ref->bits.field_13;
            operand->bits.field_8 = ref->bits.field_8;
            replace(t, ref, operand);
            Tuple::Free(base);
            break;
        }
        case 0x501: {
            Tuple *operand = Tuple::MakeIndir(0x501, ref->type, 0, 0, 0, index, (unsigned)ref->reg,
                                              ref->field_3c);
            SetOffset(operand, offset, t);
            operand->bits.scale = ScaleLog(scale);
            operand->bits.segment = ref->bits.segment;
            operand->bits.field_13 = ref->bits.field_13;
            operand->bits.field_8 = ref->bits.field_8;
            replace(t, ref, operand);
            break;
        }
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
                tagSYM *sym = SymMakeEquiv(base->sym, g_103fa5b0, (unsigned short)base->type.Size(), (long)offset);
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
            } else if ((HasDef(t->dst) && (base->kind != KIND_REG || base->sym->def))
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
                SetOffset(t->src, offset, t);
            }
            break;
        case 0x4ff: {
            Tuple *dst;
            if (scale <= 1 && !(!tls_115b0 && offset != 0) && !(tls_115b0 && !FitsInt32(offset))
                && (dst = t->dst, HasDef(dst) || base->kind == KIND_REG || base->sym != dst->sym)
                && !(base->kind == KIND_REG && index->kind == KIND_REG && dst->kind == KIND_REG
                     && ((dst->reg && dst->reg->field_8 == 2) || (base->reg && base->reg->field_8 == 2))
                     && base->sym != dst->sym)) {
                // a plain add
                if (offset != 0)
                    base = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(t->type, offset),
                                                Tuple::InsertBefore, t)->dst;
                t->opcode = MapOpcode(3);
                Tuple::AppendSrc(t, base);
                Tuple::AppendSrc(t, index);
                if (HasDef(index)) {
                    Tuple *def = index->sym->def;
                    if (def->opcode == 0x13b) {
                        Tuple::ReplaceSrc(t, index, def->src);
                        Tuple::Remove(def, 0);
                    }
                }
            } else if (tls_115b0 && offset != 0 && FitsInt32(offset)) {
                Tuple *operand;
                if (scale == 1) {
                    operand = Tuple::MakeEa(0x4fe, t->type, 0, (long)offset, index, 0);
                } else {
                    operand = Tuple::MakeEa(0x501, t->type, 0, (long)offset, 0, index);
                    operand->bits.scale = ScaleLog(scale);
                }
                Tuple *part = Tuple::MakeTmpUnary(0x114, t->type, operand, Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple::AppendSrc(t, Tuple::MakeEa(0x4ff, t->type, 0, 0, base, part->dst));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, base, index);
                SetOffset(operand, offset, t);
                operand->bits.scale = ScaleLog(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        }
        case 0x500:
            if (tls_115b0 && FitsInt32(offset)) {
                Tuple *part;
                if (offset == 0)
                    part = Tuple::MakeTmpUnary(0x114, t->type, base, Tuple::InsertBefore, t);
                else
                    part = Tuple::MakeTmpBinary(3, t->type, base, Tuple::MakeIntConst(g_103fa5ac, offset),
                                                Tuple::InsertBefore, t);
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x4ff, t->type, 0, 0, part->dst, index);
                operand->bits.scale = ScaleLog(scale);
                Tuple::AppendSrc(t, operand);
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x500, t->type, base->sym, 0, 0, index);
                SetOffset(operand, offset, t);
                operand->bits.scale = ScaleLog(scale);
                Tuple::AppendSrc(t, operand);
                Tuple::Free(base);
            }
            break;
        case 0x501: {
            Tuple *dst;
            if (offset == 0
                && (dst = t->dst,
                    (HasDef(dst) && (index->kind != KIND_REG || index->sym->def) && !AdrUsedInAdr(t))
                    || (index->kind == KIND_REG && index->sym == t->dst->sym))
                && !index->sym->field_44) {
                t->opcode = MapOpcode(0x288);
                Tuple::AppendSrc(t, index);
                Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, ScaleLog(scale)));
            } else {
                t->opcode = MapOpcode(0x114);
                Tuple *operand = Tuple::MakeEa(0x501, t->type, 0, 0, 0, index);
                SetOffset(operand, offset, t);
                operand->bits.scale = ScaleLog(scale);
                Tuple::AppendSrc(t, operand);
            }
            break;
        }
        }
    }
}
