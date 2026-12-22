// The walk over a whole function that puts instructions into the form global optimisation expects: memory operands get
// their displacement folded into an address register, float divisions become multiplications, integer remainders by a
// constant become divide, multiply and subtract, and each temporary's defining and using blocks are recorded
// (globopt.obj).
// build: /O2

struct tagSYMBOL;
struct tagHASHENTRY;
struct tagGOPTLIST;
struct tagBV;
struct s_realt;
class Tuple;

enum tagMEMPOOL { POOL_0 };
enum FPMOperation { FPM_0 };

class TupleType {
public:
    unsigned bits;                              // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d  1: instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags;                      // 0x1c
    unsigned short line;                        // 0x20
    unsigned short field_22;
    union {                                     // 0x24
        struct tagSYM *sym;
        struct { unsigned char field_24; unsigned char cseState; };
    };
    struct tagBLOCKINFO *blockInfo;             // 0x28  of a block start
    int field_2c;
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34
    int field_38;                               // 0x38  displacement of a memory operand; bit 0 of a byte elsewhere
    Tuple *inlineList;                          // 0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;                   // 0x48

    unsigned char get_kind();
    void set_isGcPtrRef(unsigned char v);

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasVolatile(Tuple *t);
    static int __fastcall HasVolatileSrc(Tuple *t);
    static int __fastcall HasVolatileDst(Tuple *t);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static int __fastcall CallReferenceTooBigPasIndex(Tuple *t);
    static int __fastcall QueryCallSideEffect(Tuple *t);
    static unsigned char __fastcall QuerySideEffectDst(Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char how);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static void __fastcall FreeList(Tuple *t);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall SetKind(Tuple *t, unsigned char kind);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall Volatilize(Tuple *t, int how);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *src);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

// A symbol that an instruction's operands name.
struct tagSYMINFO {                             // what tagSYM::info points to
    unsigned char field_0[0x10];
    int field_10;
    unsigned char field_14[0x20];
    tagSYMINFO *nextTouched;                    // 0x34  the symbols this walk has listed something for
    unsigned char field_38[0x18];
    tagGOPTLIST *copies;                        // 0x50
    unsigned char field_54[8];
    tagGOPTLIST *defs;                          // 0x5c
    tagGOPTLIST *uses;                          // 0x60
};

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                          // 0x04
    unsigned char symKind;                      // 0x08
    unsigned char field_9;
    unsigned char flagsA;                       // 0x0a
    unsigned char flagsB;                       // 0x0b  4: used in more than one block
    tagSYMINFO *info;                           // 0x0c
    unsigned char field_10[8];
    Tuple *def;                                 // 0x18
    tagHASHENTRY *hash;                         // 0x1c
    unsigned char field_20[0x1c];
    struct tagBLOCKINFO *defBlock;              // 0x3c
    struct tagBLOCKINFO *useBlock;              // 0x40
    unsigned char field_44[0x20];
};

struct tagREGIONLINK {
    unsigned char field_0[8];
    tagREGIONLINK *next;                        // 0x08
    unsigned char field_c[0x40];
    unsigned flags;                             // 0x4c
};

struct tagBLOCKINFO {
    unsigned char field_0[0xac];
    tagREGIONLINK *regions;
};

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
    bool get_ipRecursive();
    bool get_ipHasOnlyCanCseIntrinsics();
};

struct tagFUNCSYMINFO {
    unsigned char field_0[0x50];
    BottomUpInformation bottomUp;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned flags;                             // 0x20
    unsigned char field_24[0x10];
    unsigned char symbolClass;                  // 0x34  4: a function
    unsigned char field_35[6];
    unsigned field_3b_0 : 15;                   // 0x3b
    unsigned hasInfo : 1;
    unsigned char field_3f[0x19];
    tagFUNCSYMINFO *funcInfo;                   // 0x58
};

#pragma pack(push, 4)
struct tagCONSTTUPLE {                          // a constant operand
    unsigned char field_0[0x24];
    unsigned char real[4];                      // 0x24  a float constant starts here
    __int64 value;                              // 0x28
};
#pragma pack(pop)
#pragma pack(pop)

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                               // 0x1c
    Tuple *last;                                // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *head;
    tagBLOCK *tail;
};

struct tagFUNC {
    tagSYMBOL *symbol;                          // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                        // 0x08
    unsigned char field_c[0x3c];
    int lineBase;                               // 0x48
    unsigned char field_4c[0x98];
    unsigned flags;                             // 0xe4
};

struct tagSYMCHUNK {
    tagSYMCHUNK *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};

struct tagSYMPOOL {
    unsigned char field_0[0x10];
    tagSYMCHUNK *chunks;
};

struct tagBV {
    void *field_0;
    int pool : 8;
    unsigned size : 24;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    unsigned char field_8[0x10];
};

struct ThreadState {
    unsigned char field_0[0xde74];
    tagBV *initializerRefs;
};

// A register operand as the free list hands it out.
struct TupleBase {
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;
    int field_14[4];
};

class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                // 0x24
    tagSYM *reg;                                // 0x28
    RegTuple() { kind = 1; }
};

extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
extern "C" int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b);
void __cdecl warning(unsigned level, int number, ...);

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall MapOpcode(unsigned long opcode);
__int64 __fastcall our_abs64(__int64 value);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int how);
tagSYM *__fastcall SymMakeTmpReg(TupleType type);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
int __fastcall MscInitializerOptsAreAllowed(tagFUNC *func);
void __fastcall GoptListInit();
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
void __fastcall GoptTrackInitializerReferenced(tagFUNC *func, Tuple *t);
void __fastcall GoptCheckTooCheapCse(Tuple *t);
void __fastcall GoptCanonMbAssign(Tuple *t);
void __fastcall GoptRewriteDeadPopState(Tuple *t);
unsigned char __fastcall GoptIsExpressionRootCallInstruction(Tuple *t);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *t, Tuple *def);
unsigned char __fastcall GoptCheckAssumeNoevalExpr(Tuple *t, int *data);
unsigned char __fastcall GoptMarkNodesDontUse4CSE(Tuple *t, int *data);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
unsigned char __fastcall FPMIsPowTwo(Tuple *t);
unsigned char __fastcall GCAddIsInteriorPointer(Tuple *t);
unsigned char __fastcall GCHashEntryIsInteriorPointer(tagHASHENTRY *entry);
int __fastcall SduWalkTree(Tuple *tree, unsigned char (__fastcall *visit)(Tuple *, int *));
void __fastcall SduMoveTreeBefore(Tuple *where, Tuple *tree);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int how);
void __fastcall LoptAppendBlockMoveInitType(Tuple *t, TupleType type, unsigned char how);
int __fastcall MsIntConsiderDiv(Tuple *t);

extern const tagINTR_INFO Intrin_attrs[];
extern s_realt Flone;
extern TupleType g_103e7920;
extern TupleType g_103e7924;
extern void *g_103e5f30;                        // CGnodes
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) unsigned char tls_f5b4;
extern __declspec(thread) int tls_dd00;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) tagSYMINFO *tls_de34;
extern __declspec(thread) Tuple *tls_7ac;
extern __declspec(thread) tagSYMPOOL *tls_11534;

// Is the operand a register or symbol (kind 1 or 2)?
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Is the operand a memory reference (kind 5 or 6)?
static __forceinline int IsMemory(const Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsConstant(const Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTempReg(const Tuple *t)
{
    return IsReg(t) && t->sym->symKind == 3;
}

static __forceinline bool HasDef(const Tuple *t)
{
    return IsReg(t) && t->sym->def;
}

static __forceinline bool IsVolatileOperand(Tuple *t)
{
    int leaf = (1 << t->kind) & 0x7e;
    if (leaf) {
        if (t->operandFlags & 0x100)
            return true;
    } else if (t->flags & 1) {
        if (Tuple::HasVolatileSrc(t) || Tuple::HasVolatileDst(t))
            return true;
    }
    return false;
}

static __forceinline void SetSymDef(Tuple *operand, Tuple *def)
{
    if (operand->sym->info->field_10)
        SymSetSyDef(operand->sym, def);
    else
        operand->sym->def = def;
}

// Is it one of the integer base types (1 to 4)?
static __forceinline int IsIntegerType(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsPowerOfTwo(__int64 value)
{
    return ((our_abs64(value) - 1) & our_abs64(value)) == 0;
}

// Put the symbol on the list of those with something recorded, once.
static __forceinline void Touch(tagSYMINFO *info)
{
    if (!info->nextTouched) {
        info->nextTouched = tls_de34;
        tls_de34 = info;
    }
}

// Move a memory operand's displacement into a register of its own.
static __forceinline void FoldDisplacement(Tuple *t, Tuple *mem)
{
    Tuple *value = Tuple::MakeIntConst(g_103e7920, mem->field_38);
    Tuple *load = Tuple::MakeTmpUnary(0x512, g_103e7920, value, Tuple::InsertBefore, t);
    mem->opcode = MapOpcode(0x4fe);
    if (t->cseState == 0x12)
        load->cseState = 0x12;
    mem->field_38 = 0;
    mem->src = Tuple::Copy(load->dst, POOL_0);
    mem->src->operandFlags |= 0x80;
    mem->src->operandFlags |= 0x40;
    Tuple::AppendSrcMemRefRegs(t, mem);
}

static __forceinline bool IsInteriorPointerSym(const Tuple *t)
{
    return IsReg(t) && (t->sym->flagsA & 0x40);
}

// GCAddIsInteriorPointer, which the original inlines here once.
static __forceinline bool IsInteriorPointerAdd(Tuple *t)
{
    Tuple *a = t->src;
    if (IsInteriorPointerSym(a))
        return true;
    Tuple *b = a->next;
    if (IsInteriorPointerSym(b))
        return true;
    if (HasDef(a)) {
        if ((a->sym->def->flags & 0x80) || GCAddIsInteriorPointer(a->sym->def))
            return true;
    } else if (IsReg(a) && a->sym->hash) {
        if (GCHashEntryIsInteriorPointer(a->sym->hash))
            return true;
    }
    if (HasDef(b)) {
        if ((b->sym->def->flags & 0x80) || GCAddIsInteriorPointer(b->sym->def))
            return true;
    } else if (IsReg(b) && b->sym->hash) {
        if (GCHashEntryIsInteriorPointer(b->sym->hash))
            return true;
    }
    return false;
}

// GoptCheckTooCheapCse (cheapcse.cpp), inlined.
static __forceinline void CheckTooCheapCse(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode == 0x510 || t->cseState == 0x12)
        return;
    if (opcode == 0x517) {
        t->cseState = 3;
        return;
    }
    if (opcode == 0x514) {
        if ((t->type.bits & 0x1f000) == 0x5000) {
            Tuple *src = t->src;
            if ((src->type.bits & 0x1f000) == 0x5000 &&
                ((unsigned short)t->type.bits & 0xfff) >= ((unsigned short)src->type.bits & 0xfff)) {
                Tuple *dst = t->dst;
                t->cseState = 3;
                if (HasDef(dst)) {
                    Tuple *use;
                    Tuple *u = Tuple::FindUse(t, &use);
                    if (u && u->opcode == 0x50d) {
                        u = Tuple::FindUse(u, &use);
                        if (u->opcode == 0x545)
                            t->cseState = 0;
                    }
                }
            }
        }
        if (tls_123f4) {
            if (((1 << t->type.BaseType()) & 0x1e) && ((unsigned short)t->type.bits & 0xfff) == 4) {
                Tuple *src = t->src;
                if (((1 << src->type.BaseType()) & 0x1e) && ((unsigned short)src->type.bits & 0xfff) < 4)
                    t->cseState = 3;
            }
            return;
        }
        Tuple *src = t->src;
        if (src->kind == 2 && src->sym->symbol && (src->sym->symbol->flags & 0x1000000))
            t->cseState = 3;
        return;
    }
    if (opcode == 0x52c && IsInteriorPointerAdd(t)) {
        t->cseState = 3;
        return;
    }
    if (opcode == 0x51c)
        t->src->sym->def->cseState = 3;
}

// Can the whole tree that computes this operand be found through the definitions?
static __forceinline bool IsDefinedTree(const Tuple *t)
{
    return HasDef(t) ||
           (t->kind == 6 && (!t->src || HasDef(t->src)) && (!t->dst || HasDef(t->dst)));
}

static __forceinline const Tuple *TreeLeaf(const Tuple *t)
{
    return t->kind == 6 ? t->src : t;
}

// @ 0x10110030 open 87% layout: the original keeps its rare paths in the cold area; here they are in line. Also the two kind tests on one operand share a shift, the frame is 0x2c against 0x24, and register and stack slot choices differ
void __fastcall GoptCanonicalize(tagFUNC *func, unsigned char optimize)
{
    tagBLOCKINFO *block = 0;
    unsigned char initializers = MscInitializerOptsAreAllowed(func);
    if (initializers) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)12);
        bv->pool = 12;
        ThreadState *state = &tls_8;
        __assume(state != 0);
        state->initializerRefs = bv;
    }
    GoptListInit();

    Tuple *end = func->graph->tail->last;
    Tuple *next;
    for (Tuple *t = func->graph->head->first->next; t != end; t = next) {
        next = t->next;
        if (t->kind == 0x19) {
            block = t->blockInfo;
            continue;
        }
        if (!(t->flags & 1) || t->opcode == 0x512)
            continue;

        if (t->kind == 0x12 &&
            ((Intrin_attrs[t->intrinNum].flags & 0x200200000) || (Intrin_attrs[t->intrinNum].flags & 0x2000000))) {
            for (tagREGIONLINK *r = block->regions; r; r = r->next)
                r->flags |= 0x10;
        }

        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + func->lineBase;

        // x / y becomes x * (1 / y)
        if (tls_f5b4 && (t->type.bits & 0x1f000) == 0x5000 && t->opcode == 0x534) {
            Tuple *src = t->src;
            if (!(src->kind == 8 && _FMcompare(1, (const s_realt *)((tagCONSTTUPLE *)src)->real, &Flone)) &&
                (src->next->kind == 8 || !(src->next->operandFlags & 0x100)) &&
                (src->kind != 8 || src->next->kind != 8)) {
                bool exact = false;
                if (src->next->kind == 8 && FPMOperationIsAllowed((FPMOperation)7) && FPMIsPowTwo(t->src->next))
                    exact = true;
                bool allowed = FPMOperationIsAllowed((FPMOperation)6) != 0;
                if (exact || allowed) {
                    Tuple *one = Tuple::MakeFloatConst(t->type, &Flone);
                    Tuple *reciprocal = Tuple::MakeTmpBinary(0x534, t->type, one, t->src->next, Tuple::InsertBefore, t);
                    next = reciprocal;
                    Tuple::ReplaceSrc(t, t->src->next, reciprocal->dst);
                    t->opcode = MapOpcode(0x52e);
                    continue;
                }
            }
        }

        for (Tuple *s = t->src; s; s = s->next) {
            if (IsMemory(s)) {
                if (s->opcode != 0x4fe)
                    FoldDisplacement(t, s);
                else if (initializers)
                    GoptTrackInitializerReferenced(func, s);
                continue;
            }
            if (IsTempReg(s) && !s->sym->def && !(t->flags & 0x40)) {
                tagSYM *sym = s->sym;
                if (!(sym->flagsB & 4)) {
                    if (!sym->useBlock)
                        sym->useBlock = block;
                    else if (t->get_kind() != 0x13) {
                        if (sym->useBlock != block || (sym->defBlock && sym->defBlock != block))
                            sym->flagsB |= 4;
                    }
                }
                continue;
            }
            if (initializers && s->kind == 2)
                GoptTrackInitializerReferenced(func, s);
        }

        for (Tuple *d = t->dst; d; d = d->next) {
            if (IsMemory(d)) {
                if (d->opcode != 0x4fe)
                    FoldDisplacement(t, d);
            } else if (IsTempReg(d) && !d->sym->def) {
                tagSYM *sym = d->sym;
                if (!(sym->flagsB & 4)) {
                    if (!sym->defBlock)
                        sym->defBlock = block;
                    else if (!(t->opcode == 0x510 && IsConstant(t->src))) {
                        if (sym->defBlock != block || (sym->useBlock && sym->useBlock != block))
                            sym->flagsB |= 4;
                    }
                }
            }
        }

        // a remainder by a constant that is no power of two: a - (a / b) * b
        TupleType type = t->type;
        if (IsIntegerType(type) && t->opcode == 0x535) {
            Tuple *src = t->src;
            if (!HasDef(src) && IsConstant(src->next)) {
                if ((our_abs64(((tagCONSTTUPLE *)src->next)->value) <= 0 ||
                     !IsPowerOfTwo(((tagCONSTTUPLE *)src->next)->value)) &&
                    !src->next->next) {
                    Tuple *divisor = src->next;
                    Tuple *quotient = Tuple::MakeTmpBinary(0x534, type, src, divisor, Tuple::InsertBefore, t);
                    if (!MsIntConsiderDiv(quotient)) {
                        Tuple::Remove(quotient, 0);
                        continue;
                    }
                    SetSymDef(quotient->dst, quotient);
                    next = quotient;
                    Tuple *product = Tuple::MakeTmpBinary(0x52e, type, quotient->dst, divisor,
                                                          Tuple::InsertBefore, t);
                    SetSymDef(product->dst, product);
                    t->opcode = MapOpcode(0x52d);
                    *(unsigned char *)&quotient->field_38 |= 1;
                    *(unsigned char *)&product->field_38 |= 1;
                    *(unsigned char *)&t->field_38 |= 1;
                    Tuple::ReplaceSrc(t, divisor, product->dst);
                    continue;
                }
            }
        }

        if (t->opcode == 0x525)
            GoptCanonMbAssign(t);

        if (t->opcode == 0x511 && Tuple::HasVolatileSrc(t)) {
            if (!Tuple::HasVolatileDst(t)) {
                t->opcode = MapOpcode(0x512);
            } else {
                Tuple *src = t->src;
                Tuple *load = Tuple::Volatilize(
                    Tuple::MakeTmpUnary(0x512, src->type, src, Tuple::InsertBefore, t), 0);
                if (t->cseState == 0x12)
                    load->cseState = 0x12;
                if (src->flags & 0x80)
                    load->set_isGcPtrRef(1);
                Tuple::ReplaceSrcMemOpt(t, src, load->dst);
                GoptCheckTooCheapCse(load);
            }
        }

        if (t->type.BaseType() != 6 && t->type.BaseType() != 7) {
            if (t->opcode == 0x510) {
                if (IsTempReg(t->dst) && IsTempReg(t->src))
                    t->dst->sym->flagsB |= t->src->sym->flagsB & 4;
                if (t->dst->kind == 2 || t->src->kind == 2) {
                    tagSYMINFO *dstInfo = 0;
                    if (IsTempReg(t->dst) && !HasDef(t->dst)) {
                        dstInfo = t->dst->sym->info;
                        Touch(dstInfo);
                        dstInfo->defs = GoptListPush(dstInfo->defs, t);
                    }
                    tagSYMINFO *srcInfo = 0;
                    if (IsTempReg(t->src) && !HasDef(t->src)) {
                        srcInfo = t->src->sym->info;
                        Touch(srcInfo);
                        srcInfo->uses = GoptListPush(srcInfo->uses, t);
                    }
                    if (dstInfo && srcInfo)
                        srcInfo->copies = GoptListPush(srcInfo->copies, dstInfo);
                }
            } else {
                // a temporary with no single definition: give the instruction a new one and copy it
                Tuple *dst = t->dst;
                if (dst && optimize && !HasDef(dst) && IsTempReg(dst) && dst->type.BaseType() != 6 &&
                    dst->type.BaseType() != 7 &&
                    !(t->kind == 0xe && GoptIsExpressionRootCallInstruction(t))) {
                    TupleType dstType = dst->type;
                    Tuple *tmp = Tuple::MakeTmpReg(dstType);
                    Tuple *copy = Tuple::MakeUnary(0x510, dstType, dst, tmp, Tuple::InsertAfter, t);
                    next = copy;
                    if (t->cseState == 0x12)
                        copy->cseState = 0x12;
                    Tuple::ReplaceDst(t, dst, tmp);
                    tmp->sym->def = t;
                    copy->flags |= 0x40;
                }
            }
        }

        // the same for the sources, which are copied before the instruction
        bool first = true;
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->operandFlags & 0x80) {
                if (IsVolatileOperand(s))
                    continue;
                if (IsMemory(s) && s->src && Tuple::HasVolatile(s->src))
                    continue;
            }
            if (t->opcode == 0x510 && !(s->operandFlags & 0x80))
                continue;
            if (optimize && !HasDef(s) && IsTempReg(s) && s->type.BaseType() != 6 && s->type.BaseType() != 7) {
                TupleType sType = s->type;
                Tuple *tmp = Tuple::MakeTmpReg(sType);
                Tuple *copy = Tuple::MakeUnary(0x510, sType, tmp, s, Tuple::InsertBefore, t);
                tagSYMINFO *info = s->sym->info;
                Touch(info);
                info->uses = GoptListPush(info->uses, copy);
                if (t->cseState == 0x12)
                    copy->cseState = 0x12;
                s = Tuple::ReplaceSrc(t, s, tmp);
                tmp->sym->def = copy;
                if (first) {
                    next = copy;
                    first = false;
                }
                copy->flags |= 0x40;
            }
        }

        if (t->type.BaseType() != 6 && t->type.BaseType() != 7) {
            if (t->opcode == 0x510 && HasDef(t->dst) && t->src->kind == 6 &&
                !(IsTempReg(t->src->src) && !t->src->src->sym->def) && !(t->src->operandFlags & 0x100)) {
                t->opcode = MapOpcode(0x512);
            } else {
                // each memory source is loaded into a register first
                for (Tuple *s = t->src; s; s = s->next) {
                    if (IsVolatileOperand(s))
                        continue;
                    if (IsMemory(s) && s->src && IsVolatileOperand(s->src))
                        continue;
                    if (s->kind == 6) {
                        TupleType sType = s->type;
                        tagSYM *sym = SymMakeTmpReg(sType);
                        Tuple *p = tls_7ac;
                        if (p) {
                            tls_7ac = p->next;
                            memset(p, 0, sizeof(RegTuple));
                        } else {
                            p = (Tuple *)getmem(0, sizeof(RegTuple));
                        }
                        __assume(p != 0);
                        p->field_e |= 1;
                        RegTuple *reg = ::new(p) RegTuple;
                        reg->sym = sym;
                        reg->reg = sym;
                        reg->opcode = 0x4fb;
                        reg->type = sType;
                        Tuple *load = Tuple::MakeUnary(0x512, sType, (Tuple *)reg, s, Tuple::InsertBefore, t);
                        reg->sym->def = load;
                        if (t->cseState == 0x12)
                            load->cseState = 0x12;
                        if (s->flags & 0x80)
                            load->set_isGcPtrRef(1);
                        Tuple *replaced = Tuple::ReplaceAndUnlinkSrc(t, s, load->dst);
                        Tuple::Free(s);
                        s = replaced;
                        GoptCheckTooCheapCse(load);
                    }
                }
            }
        }

        // calls that the whole-program information says something about
        if (optimize && g_103e5f30 && !tls_dd00 && t->kind == 0xe && tls_1073c != 1 &&
            !Tuple::QueryCallSideEffect(t)) {
            Tuple *dst = t->dst;
            if (!(dst && Tuple::CallReferenceTooBigPasIndex(t)) &&
                !(dst && (!HasDef(dst) || Tuple::QuerySideEffectDst(dst)))) {
                tagSYMBOL *callee = Tuple::GetCallFeSym(t);
                int hasInfo;
                if (callee && callee != func->symbol && (hasInfo = callee->hasInfo) != 0 && !(callee->flags & 0x80) &&
                    !(callee->symbolClass == 4 && hasInfo &&
                      callee->funcInfo->bottomUp.get_ipIsNoReturn())) {
                    if (!t->dst) {
                        // nothing uses what the call computes
                        if (callee->funcInfo->bottomUp.get_ipRecursive())
                            warning(4, 0x2ce, und_namew(callee, 0));
                        if (tls_dccc->flags & 0x200000)
                            GoptRewriteDeadPopState(t);
                        SduRemoveNoEffect(t, 0);
                        continue;
                    }
                    bool hasMemory = false;
                    for (Tuple *d = t->dst; d; d = d->next) {
                        if (d->kind == 0xb) {
                            hasMemory = true;
                            break;
                        }
                    }
                    if (!hasMemory && callee->funcInfo->bottomUp.get_ipHasOnlyCanCseIntrinsics()) {
                        Tuple::SetKind(t, 0x12);
                        t->opcode = MapOpcode(0x553);
                        t->intrinNum = 0xba4;
                    }
                }
            }
        }

        CheckTooCheapCse(t);

        switch (t->kind) {
        case 0x12:
            if (optimize && t->kind == 0x12 && (unsigned)(t->intrinNum - 0xac) <= 1)
                LoptAppendBlockMoveInitType(t, g_103e7924, 1);
            break;
        case 0x14:
            switch (t->opcode) {
            case 0x577:
                if (t->src && HasDef(t->src)) {
                    Tuple *def = t->src->sym->def;
                    if (def->opcode == 0x53d)
                        def->opcode = MapOpcode(0x52d);
                }
                break;
            case 0x58d:
                // __assume: drop it if evaluating the condition would do anything, else keep its tree out of CSE
                if (t->inlineList) {
                    Tuple *e;
                    for (e = Tuple::GetListTail(t->inlineList); e; e = e->prev) {
                        if (e->opcode == 0x58e)
                            break;
                    }
                    Tuple *condition = e->src;
                    if ((IsTempReg(condition) && !condition->sym->def) ||
                        Tuple::QuerySideEffectHelper(condition, 1) ||
                        (IsDefinedTree(condition) &&
                         !SduWalkTree(TreeLeaf(condition)->sym->def, GoptCheckAssumeNoevalExpr))) {
                        Tuple::Remove(t, 0);
                        continue;
                    }
                    Tuple *prev = t->prev;
                    t->cseState = 0x12;
                    if (IsDefinedTree(condition)) {
                        SduWalkTree(TreeLeaf(condition)->sym->def, GoptMarkNodesDontUse4CSE);
                        SduMoveTreeBefore(t, TreeLeaf(condition)->sym->def);
                    }
                    Tuple::UnlinkSrc(e, condition);
                    Tuple::AppendSrc(t, condition);
                    Tuple::FreeList(t->inlineList);
                    t->inlineList = 0;
                    next = prev->next;
                }
                break;
            }
            break;
        }

        if (t->kind == 0x10) {
            Tuple *def = t->src->sym->def;
            if (def->next != t)
                Tuple::MoveBefore(t, def);
        }

        // a float copy of a temporary just computed: compute into the destination
        if (t->opcode == 0x510 && (t->type.BaseType() == 6 || t->type.BaseType() == 7)) {
            Tuple *dst = t->dst;
            if (dst->kind == 2 && IsTempReg(t->src) && !(dst->operandFlags & 0x100) &&
                !(dst->operandFlags & 0x2000) && (t->flags & 1)) {
                Tuple *prev = t->prev;
                if ((prev->flags & 1) && prev->dst && !Tuple::CmpLeafs(prev->dst, t->src) &&
                    TupleType::EquivType(prev->type, t->dst->type) &&
                    (!tls_123f4 || GoptWvmCanCopyProp(t, prev))) {
                    Tuple::ReplaceDst(prev, prev->dst, t->dst);
                    if (HasDef(t->src)) {
                        Tuple::Remove(t, 0);
                    } else {
                        Tuple::ReplaceDst(t, t->dst, t->src);
                        Tuple::ReplaceSrc(t, t->src, prev->dst);
                    }
                }
            }
        }
    }

    // forget the blocks the symbols were seen in
    for (tagSYMCHUNK *c = tls_11534->chunks; c; c = c->next) {
        for (tagSYM *sym = c->symbols; sym < c->end; sym++) {
            if (sym->symKind != 0x10)
                sym->defBlock = sym->useBlock = 0;
        }
    }
}
