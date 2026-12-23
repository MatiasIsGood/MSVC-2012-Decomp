// Late size-optimisation and SSA peephole passes.
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                 // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    union { Tuple *prev; Tuple *ud_link; };          // 0x18
    union { void *block; unsigned operandFlags; };   // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    void set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall Tuple::ReplaceSrc(Tuple *t, Tuple *a, Tuple *b, Tuple *c);
    static Tuple *__fastcall Tuple::AppendSrc(Tuple *a, Tuple *b);
    static Tuple *__fastcall Tuple::PrependSrc(Tuple *t, Tuple *a);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

// ---------------------------------------------------------------------------------------------------------------
// SzoHiGarbage: the high-half garbage pass over one block's instructions (sizeopt.obj).
// ---------------------------------------------------------------------------------------------------------------

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

// The symbol fields the size-optimisation passes read.
struct SzoSym {
    char field_0[0xc];
    SzoSym *field_c;                                // 0xc: first of a chain of symbols
    SzoSym *field_10;                               // 0x10: next in the chain
    char field_14[4];
    int field_18;                                   // 0x18: nonzero when something defines it
    char field_1c[0xc];
    int field_28;                                   // 0x28, 0x2c: a 64-bit value
    int field_2c;
    char field_30[9];
    unsigned char field_39;                         // 0x39: the high-garbage count
};

struct tagFUNC {
    char field_0[0x48];
    int lineBase;                                   // 0x48
};

struct ThreadBlock {
    char field_0[0xdcb0];
    int absoluteLine;                               // 0xdcb0
    char field_dcb4[8];
    int line;                                       // 0xdcbc
    char field_dcc0[0xc];
    tagFUNC *func;                                  // 0xdccc
};
extern __declspec(thread) ThreadBlock tls_0;

int __fastcall SmdRemoveHiGarbage(Tuple *);
Tuple *__fastcall SmdDeleteHalfInit(Tuple *);
int __fastcall SzoInstrChangeable(Tuple *, int);
int __fastcall SmdResizeWorthIt(Tuple *, int);
void __fastcall SzoResizeInstr(Tuple *, int);
int __fastcall SzoRemoveOpImp(Tuple *, int, TupleType *);
int __fastcall SzoInstrSrc1HiGarb(Tuple *);
int __fastcall SzoInstrSrc2HiGarb(Tuple *);
int __fastcall SzoInstrPropagatesHiGarbage(Tuple *);

static __forceinline unsigned short typeSize(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline unsigned regKindMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void setHiGarbage(SzoSym *sym, unsigned char value)
{
    for (SzoSym *p = sym->field_c; p; p = p->field_10)
        if (!p->field_28)
            p->field_39 = value;
}

// @ 0x10143a50 open 79% regalloc: the walk, the source and destination checks and all three resize sites are reproduced; c2 materialises 1 and 4 differently (mov vs xor/inc, push/pop) and keeps the outer loop the other way round (t in edi, first reloaded into ecx at the tail), and the 0x531 sign-mask sequence compiles with its shifts chained
int __fastcall SzoHiGarbage(tagBLOCK *block)
{
    int changed = 0;
    Tuple *first = block->first;
    Tuple *next;
    for (Tuple *t = block->end->prev; t != first; t = next) {
        next = t->prev;
        unsigned char kind = t->kind;
        if (kind >= 0xd && (kind == 0xd || (unsigned char)(kind - 0x11) <= 0xa))
            continue;
        unsigned int baseType = (t->type.bits >> 12) & 0x1f;
        if (baseType == 5 || baseType == 0xf)
            continue;
        if ((baseType == 0xc || baseType == 0xd || baseType == 0xe) && typeSize(t) <= 0x10)
            continue;
        if (typeSize(t) > 8)
            continue;
        Tuple *src = t->src;
        if (src && typeSize(src) > 8)
            continue;
        if (src && (src->type.bits & 0x1f000) == 0x5000)
            continue;
        tls_0.line = t->line;
        if (t->line)
            tls_0.absoluteLine = t->line + tls_0.func->lineBase;
        for (src = t->src; src; src = src->next) {
            SzoSym *sym = (SzoSym *)src->sym;
            if (!regKindMask(src) || !sym->field_18)
                continue;
            unsigned int bt = (src->type.bits >> 12) & 0x1f;
            if (!((1u << bt) & 0x1e))
                continue;
            unsigned int n = sym->field_28 + typeSize(src);
            if (n > 4 || t->opcode == 0x51c)
                continue;
            if (n == 1)
                setHiGarbage(sym, 0x38);
            else if (n == 2)
                setHiGarbage(sym, 0x30);
            else
                setHiGarbage(sym, 0x20);
        }
        src = t->src;
        if (src && regKindMask(src) && ((SzoSym *)src->sym)->field_18) {
            int r = SzoInstrSrc1HiGarb(t);
            if (r && regKindMask(src) && ((SzoSym *)src->sym)->field_c)
                setHiGarbage((SzoSym *)src->sym, (unsigned char)r);
        }
        src = t->src;
        if (src->next && regKindMask(src->next) && ((SzoSym *)src->next->sym)->field_18) {
            int r = SzoInstrSrc2HiGarb(t);
            if (r && regKindMask(src->next) && ((SzoSym *)src->next->sym)->field_c)
                setHiGarbage((SzoSym *)src->next->sym, (unsigned char)r);
        }
        if (SmdRemoveHiGarbage(t)) {
            changed = 1;
            continue;
        }
        if (!t->dst)
            continue;
        if (t->opcode == 0x510)
            next = SmdDeleteHalfInit(t);
        Tuple *dst = t->dst;
        if (regKindMask(dst) && ((SzoSym *)dst->sym)->field_18 && typeSize(t) > 1 &&
            SzoInstrChangeable(t, 1) && SmdResizeWorthIt(t, 1)) {
            SzoResizeInstr(t, 1);
            changed = 1;
        }
        if (regKindMask(dst) && ((SzoSym *)dst->sym)->field_18 && typeSize(t) > 4 &&
            SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4)) {
            SzoResizeInstr(t, 4);
            changed = 1;
        }
        if (typeSize(t) < 4 && SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4)) {
            SzoResizeInstr(t, 4);
            changed = 1;
        }
        dst = t->dst;
        if (regKindMask(dst) && ((SzoSym *)dst->sym)->field_18 && t->opcode == 0x531) {
            Tuple *c = t->src->next;
            if (c->kind == 7) {
                unsigned int n = 0x40 - ((SzoSym *)dst->sym)->field_39;
                __int64 hi = 0x8000000000000000i64 >> (n - 1);
                unsigned __int64 mask = (unsigned __int64)hi >> (0x40 - n);
                if ((*(unsigned __int64 *)&c->field_28 & mask) == mask) {
                    SzoRemoveOpImp(t, 1, 0);
                    changed = 1;
                    continue;
                }
            }
        }
        dst = t->dst;
        if (!regKindMask(dst) || !((SzoSym *)dst->sym)->field_18 || !((SzoSym *)dst->sym)->field_39)
            continue;
        int r = SzoInstrPropagatesHiGarbage(t);
        if (!r)
            continue;
        for (Tuple *s = t->src; s; s = s->next) {
            if ((s->operandFlags & 0x80) || !regKindMask(s) || !((SzoSym *)s->sym)->field_18)
                continue;
            if (!((SzoSym *)s->sym)->field_28 && r > ((SzoSym *)s->sym)->field_39)
                setHiGarbage((SzoSym *)s->sym, (unsigned char)r);
        }
    }
    return changed;
}

// ---------------------------------------------------------------------------------------------------------------
// PpSsaSignZeroExtendProp: propagate a sign or zero extension of a definition into its use (ssapeeps.obj).
// ---------------------------------------------------------------------------------------------------------------

// The symbol fields the SSA peepholes read.
struct PpSym {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    PpSym *base;                    // 0x0c
    char pad_10[0x10];
    unsigned number;                // 0x20
};

extern const unsigned long RegAttrib[];
extern __declspec(thread) tagSYM *tls_113f4;     // the physical register table, 0x64 bytes an entry

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall RegGetSubReg(tagSYM *s, int a, int b);

// @ 0x100816e0 open 78% regalloc: the opcode/type flow and both rewrites are reproduced; the build folds the kind==1 facts that the original re-tests (no (1<<kind)&6 test, cmp reg->kind,1 where the original compares with cl), and tls_index goes into the other register
int __fastcall PpSsaSignZeroExtendProp(Tuple *t, Tuple **out)
{
    int status = 0;
    Tuple *found;
    Tuple *def = PpSsaFindDef(t->src, &found);
    if (!def)
        return 0;
    unsigned op = def->opcode;
    if (op != 0x13b && op != 0x15b && op != 0x15c && op != 0x15d &&
        op != 0x160 && op != 0x161 && op != 0x162)
        return 0;
    if (op != 0x13b) {
        int defSign = op == 0x15b || op == 0x15c || op == 0x15d;
        int useSign;
        if (t->opcode == 0x15c)
            useSign = op == 0x15c;
        else if (t->opcode == 0x15b || t->opcode == 0x15d)
            useSign = 1;
        else
            useSign = 0;
        if (defSign != useSign)
            return 0;
    }
    Tuple *dst = def->dst;
    unsigned char kind = dst->kind;
    if (kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (reg && ((PpSym *)reg)->kind == kind) {
        if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
            return 0;
        if (RegAttrib[((PpSym *)reg)->number] & 4)
            return 0;
    }
    if (!dst->prev)
        return 0;
    Tuple *src2 = def->src;
    if (op == 0x13b || op == 0x161) {
        unsigned char k = src2->kind;
        if (k == 7 || k == 4)
            return 0;
        if (k == 3) {
            if (src2->opcode != 0x4fc)
                return 0;
        } else if (k == 5) {
            if (src2->opcode == 0x502 || src2->opcode == 0x503)
                return 0;
        } else if (k == 6) {
            if (src2->opcode == 0x504)
                return 0;
        }
    }
    Tuple *src = t->src;
    kind = src->kind;
    if (kind != 1)
        return 0;
    reg = src->reg;
    if (!reg)
        return 0;
    if (((PpSym *)reg)->kind != kind)
        return 0;
    if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
        return 0;
    if (RegAttrib[((PpSym *)reg)->number] & 4)
        return 0;
    if (!src->prev)
        return 0;
    Tuple *tdst = t->dst;
    if (((unsigned short)tdst->type.bits & 0xfff) <= ((unsigned short)dst->type.bits & 0xfff)) {
        unsigned size = (unsigned short)src2->type.bits & 0xfff;
        unsigned op2;
        if (t->opcode == 0x15c || t->opcode == 0x15d || t->opcode == 0x15b) {
            if (size == 1)
                op2 = 0x15b;
            else
                op2 = 0x15c + (size == 2);
        } else {
            if (size == 1)
                op2 = 0x15b;
            else
                op2 = 0x161 + (size == 2);
        }
        def->opcode = MapOpcode(op2);
        dst->type = tdst->type;
        def->type = tdst->type;
        dst->reg = RegGetSubReg((tagSYM *)((char *)tls_113f4 + ((PpSym *)dst->reg)->base->number * 0x64),
                                ((unsigned short)tdst->type.bits & 0xfff) * 8, 0);
        status = 1;
    }
    if (def->opcode != 0x13b &&
        ((unsigned short)src2->type.bits & 0xfff) <= ((unsigned short)src->type.bits & 0xfff) &&
        ((unsigned short)dst->type.bits & 0xfff) >= ((unsigned short)tdst->type.bits & 0xfff)) {
        t->opcode = MapOpcode(0x13b);
        src->type = tdst->type;
        t->type = tdst->type;
        src->reg = RegGetSubReg((tagSYM *)((char *)tls_113f4 + ((PpSym *)src->reg)->base->number * 0x64),
                                ((unsigned short)tdst->type.bits & 0xfff) * 8, 0);
        status = 1;
    }
    if (status) {
        *out = t;
        return 1;
    }
    return 0;
}



// ---------------------------------------------------------------------------------------------------------------
// PpSsaSplitComplexLea: split a complex LEA into its pieces (ssapeepscommon.obj).
// ---------------------------------------------------------------------------------------------------------------

struct SsaTls {
    char pad_0[0x115a4];
    int field_115a4;                               // 0x115a4 of the state at tls_8
};
extern __declspec(thread) SsaTls tls_8;

// A register symbol, as the SSA peepholes see it.
struct PpReg {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    PpReg *field_c;                 // 0x0c
    char pad_10[0x10];
    unsigned number;                // 0x20
};

unsigned __fastcall SsaAddForwardEdge();
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
void __fastcall PpAddCcDst(Tuple *);
void __fastcall PpSsaRetypeReg(Tuple *, TupleType);
Tuple *__fastcall PpSsaAllocateTmpIntReg(Tuple *);

// @ 0x100e7920 open 50% other: only the entry checks and the MakeUnary/MakeEa/ReplaceSrc rewrite blocks are reproduced; the two operand paths (src opcode 0x500 or not) and the SSA def-use fixups are approximated, and several of the original branches are missing
int __fastcall PpSsaSplitComplexLea(Tuple *t, Tuple **out)
{
    if (tls_8.field_115a4 == 0)
        return 0;
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    unsigned char kind = dst->kind;
    if (kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (!reg)
        return 0;
    if (((PpReg *)reg)->kind != kind)
        return 0;
    if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
        return 0;
    if (kind == 1 && ((PpReg *)reg)->kind == kind && (RegAttrib[((PpReg *)reg)->number] & 4))
        return 0;
    if (!dst->prev)
        return 0;
    if (src->kind != 5)
        return 0;

    Tuple *a = (Tuple *)src->field_2c;
    Tuple *b = src->src;
    Tuple *c = src->dst;
    long long value = src->field_38;
    Tuple *u = 0;
    if (src->opcode != 0x500) {
        if (!b)
            return 0;
        if (b->kind != 1)
            return 0;
        tagSYM *br = b->reg;
        if (!br)
            return 0;
        if (((PpReg *)br)->kind != 1)
            return 0;
        if (((PpReg *)br)->number == 5)
            return 0;
        if (!c)
            return 0;
        if (value == 0 && a == 0) {
            unsigned n1 = ((PpReg *)br)->number;
            unsigned m = src->operandFlags & 0xf;
            if (n1 != 0xe && n1 != 6 && n1 != 0x1e && n1 != 0x16)
                return 0;
            tagSYM *cr = c->reg;
            if (m == 0 && ((PpReg *)cr)->number != 0x16 && ((PpReg *)cr)->number != 6 &&
                ((PpReg *)cr)->number != 0xe && ((PpReg *)cr)->number != 0x1e) {
                src->src = c;
                src->dst = b;
                *out = t;
                return 1;
            }
        }
        if (c->kind == 1 && c->reg && ((PpReg *)c->reg)->kind == 1 &&
            ((PpReg *)br)->number == ((PpReg *)c->reg)->number) {
            // the source operand can be typed directly
            Tuple *e = Tuple::MakeEa(0x501, t->type, 0, 0, 0, c);
            unsigned flags = src->operandFlags & 0xf;
            e->operandFlags ^= (e->operandFlags ^ flags) & 0xf;
            Tuple::ReplaceSrc(t, src, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            e->src->prev = dst;
            *out = t;
            return 1;
        }
    } else {
        if (c->kind != 1)
            return 0;
        tagSYM *cr = c->reg;
        if (!cr)
            return 0;
        if (((PpReg *)cr)->kind != 1)
            return 0;
        if (value != 0)
            return 0;
        tagSYM *dr = dst->reg;
        if (((PpReg *)cr)->number != ((PpReg *)dr)->field_c->number) {
            Tuple *data = Tuple::MakeDataAddr(0x4fc, (tagSYM *)a);
            u = Tuple::MakeUnary(0x114, t->type, dst, data, Tuple::InsertBefore, t);
            u->dst->field_14 = (u->dst->field_14 & ~1) | 2;
            u->dst->set_ssa_DefNo(SsaAddForwardEdge());
            u->dst->prev = u;
            u->field_2c = t->field_2c;
            SsaAddAllUses(u);
            SsaRemoveAllUses(t);
            Tuple *e = Tuple::MakeEa(0x4ff, t->type, 0, 0, 0, u->dst);
            unsigned flags = src->operandFlags & 0xf;
            e->operandFlags ^= (e->operandFlags ^ flags) & 0xf;
            Tuple::ReplaceSrc(t, src, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            e->src->prev = u->dst;
            *out = t;
            return 1;
        }
    }
    if (!u) {
        u = Tuple::MakeUnary(0x114, t->type, dst, src, Tuple::InsertBefore, t);
        u->src->field_38 = 0;
        u->src->field_2c = 0;
        u->dst->set_ssa_DefNo(SsaAddForwardEdge());
        u->dst->prev = u;
        u->field_2c = t->field_2c;
        SsaAddAllUses(u);
        SsaRemoveAllUses(t);
        if (a != 0 || PpCcLiveAtTuple(t)) {
            Tuple *e = Tuple::MakeEa(0x4fe, t->type, 0, 0, u->dst, src);
            Tuple::ReplaceSrc(t, dst, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            u->dst->prev = e->src;
            *out = t;
            return 1;
        }
        t->opcode = MapOpcode(3);
        PpAddCcDst(t);
        Tuple::ReplaceSrc(t, src, u->dst, 0);
        t->src->field_14 &= 0xfffffffc;
        t->src->set_ssa_DefNo(0);
        t->src->prev = u->dst;
        Tuple *cst = Tuple::MakeIntConst(t->type, value);
        Tuple::AppendSrc(t, cst);
        SsaAddAllUses(t);
        *out = t;
        return 1;
    }
    if (value != 0)
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    if (((unsigned short)src->type.bits ^ (unsigned short)dst->type.bits) & 0xfff)
        return 0;
    {
        unsigned first = ((PpReg *)src->reg)->number;
        if (value != 0 && first == (unsigned)a)
            return 0;
        SsaRemoveAllUses(t);
        t->opcode = MapOpcode(3);
        PpAddCcDst(t);
        Tuple *e = Tuple::MakeEa(0x501, t->type, 0, 0, 0, u->dst);
        Tuple *n = Tuple::MakeUnary(0x114, t->type, dst, e, Tuple::InsertBefore, t);
        n->dst->set_ssa_DefNo(SsaAddForwardEdge());
        n->dst->prev = n;
        n->field_2c = t->field_2c;
        SsaAddAllUses(n);
        Tuple::PrependSrc(t, n->dst);
        Tuple::ReplaceSrc(t, src, n->dst, 0);
        t->src->set_ssa_DefNo(0);
        *out = t;
        return 1;
    }
}




