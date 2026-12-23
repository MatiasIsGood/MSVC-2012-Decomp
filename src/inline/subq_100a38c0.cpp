// CleanupInlinee (inline.obj): after a function has been inlined, walks the inlinee's tuple
// list and fixes it up: the line numbers of its tuples, operand tuples that have to be
// converted, ids that cross a scope, and the tuples that are no longer used.
//
// @ 0x100a38c0 open 73% partial: the operand-cleanup and type-fixup paths are reconstructed approximately; the frame (and esp,-8 vs sub esp,0x30) and register allocation differ

struct tagPROBEINFO;
struct tagSYMBOL;
struct tagTUPLELIST {
    class Tuple *tuple;
    tagTUPLELIST *next;
};

enum TyBaseType { TYB_0 };
enum TyFEAlign { TYF_0 };

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union { class tagSYM *sym; unsigned short rangeNumber; };   // 0x24
    union { int field_28; class tagSYM *reg; };                  // 0x28
    union { int field_2c; class tagSYM *indirectSym; };          // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    union { int field_40; struct { char pad_40[3]; unsigned char field_43; }; };   // 0x40
    int field_44;                                   // 0x44
    unsigned short field_48;                        // 0x48
    unsigned short field_4a;                        // 0x4a
    int field_4c;                                   // 0x4c

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static Tuple *MakeSym(unsigned long op, TupleType type, class tagSYM *sym);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                                Tuple *d, Tuple *e, unsigned short n,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *f);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static void Remove(Tuple *t, int how);
    static void Free(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    static Tuple *AppendDst(Tuple *a, Tuple *b);
};

struct tagMOD;
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *mod, unsigned long a, unsigned long b);
};

struct tagMOD {
    char pad_0[0x2c8];
    IdScopeManager *idScopeManager;                 // 0x2c8
    char pad_2cc[0x394 - 0x2cc];
    unsigned field_394;                             // 0x394
};

struct ScopeHolder {
    char pad_0[8];
    tagMOD *scope;                                  // 0x8
};

struct tagSYMBOL {
    char pad_0[8];
    tagMOD *module;                                 // 0x8
};

struct tagSYM {
    TupleType type;                                 // 0x0
    tagSYMBOL *symbol;                              // 0x4
    unsigned char kind;                             // 0x8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                   // 0xc
    tagSYM *nextEquiv;                              // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    int field_1c;
    int field_20;
    int size;                                       // 0x24
    char field_28[8];
    unsigned char alignment;                        // 0x30
};

struct BlockHead {
    char pad_0[0x1c];
    Tuple *firstTuple;                              // 0x1c
    Tuple *lastTuple;                               // 0x20
};
struct FlowGraph {
    BlockHead *firstBlock;                          // 0x0
    BlockHead *lastBlock;                           // 0x4
};
struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x0
    int field_4;
    FlowGraph *flowGraph;                           // 0x8
};

struct ThreadState {
    char pad_0[0xdcbc];
    unsigned line;                                  // 0xdcbc
    char pad_dcc0[0xdccc - 0xdcc0];
    ScopeHolder **field_dccc;                       // 0xdccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int optimizing;                                 // 0xdcf4
    char pad_dcf8[0xeae0 - 0xdcf8];
    int field_eae0;                                 // 0xeae0
    char pad_eae4[0x1073c - 0xeae4];
    int pogoPhase;                                  // 0x1073c
    char pad_10740[0x10770 - 0x10740];
    int field_10770;                                // 0x10770
    char pad_10774[0x123f4 - 0x10774];
    int field_123f4;                                // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

int __fastcall InDPStubProcessing();
int __fastcall IsDPDebugCodegen();
int __fastcall IsDPWrappedIntrinsic(Tuple *t);
int __fastcall WrnUpdateMarklist(tagTUPLELIST **list, Tuple *a, Tuple *b);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int);
Tuple *__fastcall RdrAddCvts(Tuple **p, TupleType type, Tuple *t);
int __fastcall AsmReachesExit(Tuple *t);
tagSYMBOL *__fastcall newlabel();
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long, long);
extern TupleType g_103e7a80, g_103e7a84, g_103e7a88, g_103e7a8c, g_103e7a90;

static __forceinline int IsRegKind(Tuple *t)
{
    return t != 0 && t->kind == 7;
}

static __forceinline int IsSmallPowerOf2(unsigned short size)
{
    return size != 0 && size <= 8 && (size & (size - 1)) == 0;
}

tagPROBEINFO *__fastcall CleanupInlinee(tagFUNC *inl, tagFUNC *f, tagSYM *retSym, Tuple *call,
                                        tagSYM *chain, tagTUPLELIST **list)
{
    unsigned op;
    if (retSym != 0) {
        unsigned char kind = retSym->kind;
        op = (kind == 3 || kind == 4 || kind == 5 || kind == 6) ? 0x4fc : 0x4fd;
    } else {
        // shortcut: the 5th argument is an opcode-sized value; read as an unsigned.
        op = (unsigned)chain;
    }

    tagMOD *mod = inl->sym->module;
    tagMOD *scope = (*tls_0.field_dccc)->scope;
    unsigned char keepLines = 1;
    if ((f->sym->module->field_394 & 0x1000) != 0)
        if ((mod->field_394 & 0x1000) != 0)
            keepLines = 0;

    tagPROBEINFO *probe = 0;
    int count = 0;
    unsigned char wrapped = 0;
    Tuple *t = inl->flowGraph->firstBlock->firstTuple;
    while (t != 0) {
        Tuple *next = t->next;
        if (keepLines && !InDPStubProcessing())
            t->line = call->line;
        if (InDPStubProcessing() && IsDPWrappedIntrinsic(t) && t->line == 0)
            wrapped = 1;
        if (wrapped)
            t->line = call->line;

        unsigned long opcode = t->opcode;
        if ((t->flags & 1) != 0) {
            if (t->kind != 0x14 || opcode != 0x58f) {
                if (opcode - 0x52c <= 0x18) {
                    switch (opcode) {
                    case 0x52f: case 0x539: case 0x53a: case 0x53b: case 0x53c: case 0x53e: {
                        Tuple *src = t->src;
                        unsigned char f12 = IsRegKind(src) && src->field_28 == 0 && src->field_2c == 0;
                        unsigned char f13 = IsRegKind(src) && src->field_28 == 1 && src->field_2c == 0;
                        unsigned char ch = 0, al = 0;
                        if (src != 0 && IsRegKind(src->next) && src->next->field_28 == 0 &&
                            src->next->field_2c == 0)
                            ch = 1;
                        if (src != 0 && IsRegKind(src->next) && src->next->field_28 == 1 &&
                            src->next->field_2c == 0)
                            al = 1;
                        unsigned char cl = opcode == 0x52c && (f12 || ch);
                        unsigned char ah = opcode == 0x52d && ch;
                        unsigned char ch2 = opcode == 0x52e && (f13 || al);
                        unsigned char al2 = opcode == 0x534 && al != 0;
                        if (!(cl || ah || ch2 || al2))
                            tls_0.field_eae0++;
                        break;
                    }
                    default:
                        tls_0.field_eae0++;
                        break;
                    }
                } else {
                    tls_0.field_eae0++;
                }
            }
        }

        if (opcode == 0x5a3) {
            ++count;
        } else if (opcode == 0x5a4) {
            --count;
        } else if (count == 0 && opcode == 0x545) {
            if ((t->field_43 & 1) == 0) {
                if (scope != mod)
                    t->field_44 = scope->idScopeManager->EncodeIdCrossScope(mod, 0, t->field_44);
                t->field_43 |= 1;
            }
        } else if (count == 0 && opcode == 0x579) {
            Tuple *p = (Tuple *)t->field_3c;
            p = (Tuple *)p->next;
            p = (Tuple *)p->dst;
            p = (Tuple *)p->opcode;
            p = (Tuple *)p->vtable;
            Tuple *s = (Tuple *)p->block;
            tagMOD *m = mod;
            tagMOD *sc = scope;
            while (s != 0) {
                if (s->opcode == 0x545 && (s->field_43 & 1) == 0) {
                    if (sc != m)
                        s->field_44 = sc->idScopeManager->EncodeIdCrossScope(m, 0, s->field_44);
                    s->field_43 |= 1;
                }
                s = s->next;
            }
        } else if (opcode == 0x528) {
            if (IsDPDebugCodegen()) {
                if (t->line != 0) {
                    unsigned old = tls_0.line;
                    tls_0.line = t->line;
                    Tuple::MakeIntrinsic(0x992, g_103e7a84, 0, 0, 0, 0, 0, 0,
                                         Tuple::InsertBefore, t);
                    tls_0.line = old;
                }
            }
            if (retSym != 0) {
                Tuple *src = t->src;
                if (((1u << src->kind) & 6) != 0 && src->sym->definition != 0) {
                    TupleType type;
                    type.bits = t->type.bits;
                    unsigned base = type.BaseType();
                    unsigned short size = type.Size();
                    if ((base == 6 || base == 7) && !(IsSmallPowerOf2(size) && tls_0.field_123f4 == 0)) {
                        // convert the operand: size constant, symbol, and a 0x525 unary
                        Tuple *c = Tuple::MakeIntConst(g_103e7a80, (__int64)size);
                        Tuple *s = Tuple::MakeSym(op, type, retSym);
                        Tuple *u = Tuple::MakeMbUnary(0x525, type, t->src, c, s,
                                                      Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase != 0) {
                            u->reg = t->reg;
                            t->reg = 0;
                        }
                        u->line = t->line;
                        WrnUpdateMarklist(list, t, 0);
                        Tuple::Remove(t, 0);
                    } else {
                        Tuple *s = Tuple::MakeSym(op, type, retSym);
                        Tuple *u = Tuple::MakeUnary(0x510, type, t->src, s,
                                                    Tuple::InsertBefore, t);
                        u->line = t->line;
                        WrnUpdateMarklist(list, t, 0);
                        Tuple::Remove(t, 0);
                    }
                } else {
                    TupleType type;
                    type.bits = t->type.bits;
                    unsigned base = type.BaseType();
                    unsigned short size = type.Size();
                    if ((base == 6 || base == 7) && IsSmallPowerOf2(size) && tls_0.field_123f4 != 0) {
                        // convert the operand: size constant, symbol, and a 0x525 unary
                        Tuple *c = Tuple::MakeIntConst(g_103e7a80, (__int64)size);
                        Tuple *s = Tuple::MakeSym(op, type, retSym);
                        Tuple *u = Tuple::MakeMbUnary(0x525, type, t->src, c, s,
                                                      Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase != 0) {
                            u->reg = t->reg;
                            t->reg = 0;
                        }
                        u->line = t->line;
                        WrnUpdateMarklist(list, t, 0);
                        Tuple::Remove(t, 0);
                    } else if (t->type.IsCompatibleWith(retSym->type)) {
                        Tuple *s = Tuple::MakeSym(op, t->type, retSym);
                        Tuple *u = Tuple::MakeUnary(0x510, t->type, t->src, s,
                                                    Tuple::InsertBefore, t);
                        u->line = t->line;
                        WrnUpdateMarklist(list, t, 0);
                        Tuple::Remove(t, 0);
                    } else {
                        Tuple *src2 = t->src;
                        RdrAddCvts(&src2, retSym->type, (Tuple *)&t->prev);
                        Tuple *s = Tuple::MakeSym(op, retSym->type, retSym);
                        Tuple *u = Tuple::MakeUnary(0x510, retSym->type, t->src, s,
                                                    Tuple::InsertBefore, t);
                        u->line = t->line;
                        WrnUpdateMarklist(list, t, 0);
                        Tuple::Remove(t, 0);
                    }
                }
            } else {
                for (Tuple *s = t->src; s != 0; s = s->next) {
                    if (((1u << s->kind) & 6) != 0) {
                        tagSYM *sym = s->sym;
                        if (sym->definition != 0)
                            SduRemoveNoEffect(sym->definition, 0);
                    }
                }
                if (tls_0.pogoPhase == 2)
                    probe = (tagPROBEINFO *)t->field_28;
                WrnUpdateMarklist(list, t, 0);
                Tuple::Remove(t, 0);
            }
        } else if (opcode == 0x555) {
            if (retSym != 0 && AsmReachesExit(t)) {
                TupleType type;
                type.bits = (unsigned)retSym->type.bits;
                if (type.BaseType() == 3 || type.BaseType() == 4) {
                    TupleType tmpType;
                    tmpType.Init((TyBaseType)type.BaseType(), type.Size(), (TyFEAlign)1);
                    type.bits ^= (tmpType.bits ^ type.bits) & 0x1ffff;
                }
                unsigned base = type.BaseType();
                unsigned short size = type.Size();
                if (size > 4 && base != 5 && base != 0xf &&
                    !TupleType::EquivType(type, g_103e7a88) &&
                    !TupleType::EquivType(type, g_103e7a8c) &&
                    !TupleType::EquivType(type, g_103e7a90) &&
                    !(base == 0xc && size <= 0x10) && !(base == 0xd && size <= 0x10) &&
                    !(base == 0xe && size <= 0x10)) {
                    TupleType ntype;
                    ntype.Init((TyBaseType)base, 4, (TyFEAlign)size);
                    tagSYM *eq = SymMakeEquiv(retSym, 0, ntype, 4, 0);
                    Tuple *s = Tuple::MakeSym(op, ntype, eq);
                    Tuple::AppendDst(t, s);
                    Tuple *ex = Tuple::MakeExcept(0x577, ntype);
                    Tuple::InsertAfter(t, ex);
                    Tuple::AppendSrc(ex, s);
                    tagSYM *eq2 = SymMakeEquiv(retSym, 0, ntype, 4, 0);
                    Tuple *s2 = Tuple::MakeSym(op, ntype, eq2);
                    Tuple::AppendDst(t, s2);
                } else {
                    Tuple *s = Tuple::MakeSym(op, type, retSym);
                    Tuple::AppendDst(t, s);
                }
            }
            if (keepLines && t->field_3c != 0) {
                for (Tuple *p = (Tuple *)t->field_3c; p != 0; p = p->next)
                    p->line = call->line;
            }
        } else if (t->kind == 0x16) {
            switch (opcode) {
            case 0x599:
                if (IsDPDebugCodegen()) {
                    for (Tuple *p = t->prev; p != 0; p = t->prev) {
                        if (p->kind != 0x11 || p->field_3c != 0)
                            break;
                        unsigned long pop = p->opcode;
                        if (pop == 0x54d)
                            break;
                        if (!(pop <= 0x5bb || pop >= 0x71d || pop == 0x627 || pop == 0x63f ||
                              pop == 0x6ae || pop == 0x6af))
                            break;
                        Tuple::MoveBefore(p, t);
                    }
                }
                // fall through
            case 0x598:
                if (IsDPDebugCodegen()) {
                    t->rangeNumber = 1;
                } else if (tls_0.optimizing == 0) {
                    WrnUpdateMarklist(list, t, 0);
                    t->prev->next = t->next;
                    t->next->prev = t->prev;
                    Tuple::Free(t);
                } else {
                    t->rangeNumber = 1;
                }
                break;
            case 0x59f: case 0x5ac: case 0x5ad: case 0x5ae: case 0x5af: case 0x5b0:
            case 0x5b1: case 0x5b4: case 0x5b5: case 0x5b6: case 0x5b7: case 0x5b8:
            case 0x5b9:
                if (tls_0.optimizing == 0) {
                    WrnUpdateMarklist(list, t, 0);
                    t->prev->next = t->next;
                    t->next->prev = t->prev;
                    Tuple::Free(t);
                } else {
                    t->rangeNumber = 1;
                }
                break;
            default:
                WrnUpdateMarklist(list, t, 0);
                t->prev->next = t->next;
                t->next->prev = t->prev;
                Tuple::Free(t);
                break;
            }
        } else if (opcode == 0x54e) {
            if (tls_0.pogoPhase != 2 || tls_0.field_10770 == 0) {
                Tuple *label = Tuple::FindPrevLabelOrInstrBB(f->flowGraph->lastBlock->lastTuple);
                if (label == 0 || label->kind != 0x1a) {
                    label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertBefore(f->flowGraph->lastBlock->lastTuple->prev, label);
                }
                Tuple::ReplaceBranchTarget(t, label, 0);
            }
        }

        t = next;
    }
    return probe;
}
