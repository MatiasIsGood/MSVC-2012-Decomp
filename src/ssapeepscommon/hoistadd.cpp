// build: ltcg
// Hoist a constant or symbol displacement into the definition of an add operand.
enum tagMEMPOOL { MP_DEFAULT };
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[0x17];
    unsigned number;                             // 0x20
    char pad_24[0x40];
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    unsigned ssaKind : 2;
    unsigned ssa : 30;                                // 0x14
    union { Tuple *def; Tuple *prev; };              // 0x18
    unsigned scale : 4;                          // 0x1c
    unsigned field_1c : 28;
    int field_20;
    tagSYM *sym;
    union { tagSYM *reg; long value; };           // 0x28
    union { tagSYM *symbol; int field_2c; };      // 0x2c
    Tuple *src, *dst;
    long offset;                                 // 0x38

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);

    __forceinline bool HasSymbol() const { return ((1u << kind) & 6) != 0; }
    __forceinline bool IsAddress() const { return ((1u << kind) & 0x60) != 0; }
    __forceinline bool IsReg() const { return kind == 1 && reg && reg->kind == 1; }
    __forceinline void LinkUse(Tuple *definition) {
        ssaKind = 0;
        ssa = 0;
        def = definition;
    }
};
struct DefUses { unsigned count, capacity; void *list; };
struct TargetOptions { char pad[0x364]; unsigned char vex; };
// The standalone LTCG link places this part of the thread block at +0x160.
struct HoistTls {
    char field_160[0x850 - 0x160];
    TargetOptions *options;                      // 0x850
    char pad_854[0x113f4 - 0x854];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char pad_113f8[0x114cc - 0x113f8];
    DefUses *uses;                               // 0x114cc: SSA uses of each definition
};
extern __declspec(thread) HoistTls tls_160;
extern const unsigned long RegAttrib[], Vex_Opcodes[];
extern const unsigned short g_1001ad30[];
__declspec(noreturn) void assert(const unsigned short *, int);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
int PpSsaOperandTupleIsLive(Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// Tuple::Remove never reads its second argument: with its body here the link leaves edx alone at the call.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool CanHoist(Tuple *leaf)
{
    if (!leaf->HasSymbol() && !leaf->IsAddress())
        return false;
    if (leaf->IsReg() && (RegAttrib[leaf->reg->number] & 4))
        return false;
    return leaf->def && leaf->IsReg();
}

static __forceinline unsigned FlagUses(Tuple *instr)
{
    Tuple *flags = Tuple::FindDstRegInterf(instr, &tls_160.regs[0x161]);
    return tls_160.uses[flags->ssa].count;
}

// @ 0x1021f1b0 open 90% regalloc: operand tests, scale division and effective address construction differ
int PpSsaHoistAddImmed(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    int outerEa = 0;
    long delta = 0;
    tagSYM *symbol = 0;
    int adjustBoth = 0;
    int adjustIndex = 0;
    switch (t->opcode) {
    case 3:
        if (src->next->kind == 7)
            delta = src->next->value;
        else if (src->next->kind == 3)
            symbol = src->next->sym;
        else
            return 0;
        break;
    case 0x75: delta = -1; break;
    case 0xf7: delta = 1; break;
    case 0x114:
        if (src->kind != 5 || src->opcode != 0x4fe)
            return 0;
        delta = src->offset;
        if (!delta && !src->symbol)
            return 0;
        symbol = src->symbol;
        outerEa = 1;
        if (!CanHoist(src->src))
            return 0;
        break;
    case 0x29e:
        if (src->next->kind != 7)
            return 0;
        delta = -src->next->value;
        break;
    default:
        return 0;
    }

    if (!outerEa) {
        if (!CanHoist(src))
            return 0;
        if (!t->dst->IsReg())
            assert(g_1001ad30, 0x168b);
        if (t->dst->reg != src->reg)
            assert(g_1001ad30, 0x168c);
    }
    if (t->dst->reg->number == 5)
        return 0;
    if (!outerEa && FlagUses(t))
        return 0;
    Tuple *base = outerEa ? src->src : src;
    Tuple *use = base->def;
    if (tls_160.uses[use->ssa].count > 1)
        return 0;
    Tuple *prev = use->def;
    if (prev->opcode == 0x114) {
        Tuple *ea = prev->src;
        if (ea->kind != 5 || !ea->src || !ea->dst || ea->offset || ea->symbol)
            return 0;
        if (prev->type.Size() < t->type.Size())
            return 0;
        unsigned shift = ea->scale;
        int doubled = !shift && ea->src->IsReg() && ea->dst->IsReg() &&
                      ea->src->reg->number == ea->dst->reg->number;
        int forwardBase = 0;
        int reuseIndex = 0;
        if (doubled) {
            if (!PpCanPropagateForward(ea->src, prev, t))
                return 0;
        } else {
            if (outerEa) {
                if (base->type.Size() != ea->src->type.Size())
                    return 0;
            } else if (ea->src->type.Size() != t->type.Size()) {
                return 0;
            }
            if (!symbol && shift) {
                reuseIndex = prev->dst->reg != ea->dst->reg && !PpSsaOperandTupleIsLive(prev, ea->dst);
                if (ea->dst->reg == ea->src->reg)
                    adjustBoth = delta % ((1 << shift) + 1) == 0;
                if (prev->dst->reg != ea->src->reg || reuseIndex)
                    adjustIndex = delta % (1 << shift) == 0;
            }
            if (PpCanPropagateForward(ea->src, prev, t))
                forwardBase = 1;
            else if (ea->scale || !PpCanPropagateForward(ea->dst, prev, t))
                return 0;
        }
        if (t->opcode == 3 || t->opcode == 0x29e)
            Tuple::RemoveSrc(t, t->src->next);
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        if (doubled) {
            t->opcode = 0x114;
            Tuple *sum = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
            sum->scale = 1;
            Tuple::ReplaceSrc(t, t->src, sum);
            Tuple::Remove(prev, 1);
        } else if (!adjustIndex && !adjustBoth) {
            if (!outerEa)
                t->opcode = 3;
            Tuple *replacement;
            if (forwardBase) {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, ea->src);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->src);
                }
                if (!ea->scale) {
                    replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->dst, 0);
                } else {
                    replacement = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
                    replacement->scale = ea->scale;
                }
            } else {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, ea->dst);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->dst);
                }
                replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->src, 0);
            }
            Tuple::ReplaceSrc(prev, ea, replacement);
            SsaAddAllUses(prev);
        } else {
            long displacement = delta / ((1 << ea->scale) + adjustBoth);
            Tuple *index = ea->dst;
            TupleType type = index->type;
            Tuple *addr = Tuple::MakeEa(0x4fe, type, 0, displacement, index, 0);
            Tuple *dest = reuseIndex && (adjustBoth || index->reg != ea->src->reg) ? index->def : prev->dst;
            Tuple *add = Tuple::MakeUnary(0x114, type, dest, addr, Tuple::InsertBefore, prev);
            add->dst->ssa = SsaAddForwardEdge();
            add->dst->def = add;
            add->field_2c = prev->field_2c;
            SsaAddAllUses(add);
            Tuple *sum = Tuple::MakeEa(0x4ff, type, 0, 0, adjustBoth ? add->dst : ea->src, add->dst);
            sum->scale = ea->scale;
            Tuple::ReplaceSrc(prev, ea, sum);
            sum->dst->LinkUse(add->dst);
            if (adjustBoth)
                sum->src->LinkUse(add->dst);
            SsaAddAllUses(prev);
            t->opcode = 0x13b;
            Tuple *flags = Tuple::FindDstRegInterf(t, &tls_160.regs[0x161]);
            if (flags)
                Tuple::RemoveDst(t, flags);
            if (outerEa) {
                Tuple *copy = Tuple::Copy(t->src->src, MP_DEFAULT);
                SzoRetypeLeaf(copy, t->dst->type, 0);
                Tuple::ReplaceSrc(t, t->src, copy);
            }
        }
    } else {
        if (prev->opcode != 3)
            return 0;
        Tuple *left = prev->src;
        Tuple *right = left->next;
        if (!left->IsReg())
            assert(g_1001ad30, 0x178c);
        if (left->reg->number != use->reg->number)
            assert(g_1001ad30, 0x178d);
        if (outerEa) {
            if (right->kind != 1 || src->src->type.Size() != right->type.Size())
                return 0;
        } else if (right->kind != 1) {
            if (!((1u << right->kind) & 0x7e))
                return 0;
            if (src->type.Size() != right->type.Size())
                return 0;
        }
        if (!PpCanPropagateForward(right, prev, t) || FlagUses(prev))
            return 0;
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        switch (t->opcode) {
        case 3: case 0x29e: {
            Tuple *a = prev->src->next;
            Tuple *b = t->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::UnlinkSrc(t, b);
            Tuple::AppendSrc(prev, b);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x75: case 0xf7: {
            Tuple *a = prev->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x114: {
            Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, prev->src->next);
            Tuple::ReplaceSrc(t, t->src, sum);
            if (!symbol) {
                Tuple *imm = Tuple::MakeIntConst(prev->type, delta);
                Tuple::ReplaceSrc(prev, prev->src->next, imm);
            } else {
                Tuple *addr = Tuple::MakeEa(0x4fe, prev->type, symbol, delta, prev->src, 0);
                Tuple::RemoveSrc(prev, prev->src->next);
                Tuple::ReplaceSrc(prev, prev->src, addr);
                prev->opcode = 0x114;
            }
            break;
        }
        }
        if (t->opcode != 0x114) {
            unsigned long op = t->opcode;
            if (tls_160.options->vex && op >= 1 && op <= 0x4f4)
                op = Vex_Opcodes[op];
            prev->opcode = op;
            t->opcode = 3;
            Tuple::FindDstRegInterf(t, &tls_160.regs[0x161])->reg = &tls_160.regs[0x161];
        }
        SsaAddAllUses(prev);
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}
