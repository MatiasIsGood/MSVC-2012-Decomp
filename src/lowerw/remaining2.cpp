// Further lowerw.obj helpers. Best-effort source with notes where codegen differs.
#include "fleet/lowerw_s007.h"
#include <string.h>
#include <malloc.h>

extern "C" void __fastcall WvmLoStatement(tagFUNC *, Tuple *);
extern "C" Tuple *__fastcall WvmMakeInstr(int, void *, void *);
extern "C" void __fastcall WvmEmitVerifiableByrefError(const unsigned short *, int);
extern "C" Tuple *__fastcall FindUse(Tuple *, void *);
extern "C" void __fastcall RemoveSrc(Tuple *, Tuple *);
extern "C" void __fastcall RemoveDst(Tuple *, Tuple *);
extern "C" tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *);
extern "C" char *__cdecl __NMSG_TEXT(int);
extern "C" void __fastcall assert(int, void *);
extern "C" int __fastcall GetIndex();
extern "C" void __fastcall Insert(Tuple *, Tuple *);
extern "C" void __fastcall Remove(Tuple *);
extern "C" void __fastcall SymMakeTmpReg(void *);
extern "C" void __fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
extern "C" void __fastcall Volatilize(Tuple *);
extern "C" void *__fastcall MakeTmpVar(void *);
extern "C" void __fastcall MakeUnary(int, void *, void *, void *);
extern "C" void __fastcall MakeIntConst(int, void *, void *, void *);
extern "C" void __fastcall FgBuildFlowGraphMinimal(tagFUNC *);
extern "C" tagSYMBOL *__fastcall newsym(int);
extern "C" int __fastcall newkey();
extern "C" void __fastcall SSSetKey(tagSYMBOL *, int);
extern "C" char *__fastcall pstrdup(char *, int);
extern "C" void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
extern "C" void *__fastcall FindSrcSym(Tuple *);
extern "C" void __fastcall WvmMakeUnary(int, void *, void *, void *);
extern "C" void __fastcall WvmMakeIntConst(int, void *, void *, void *);
extern "C" int __fastcall WvmMapCondcodeToOpcode(Tuple *, unsigned short);
extern "C" int __fastcall MapOpcode(int);

extern "C" void *g_103fa0c8, *g_103f9f08, *g_103f9f48, *g_103f9f88, *g_103f9fc8;
extern "C" int g_103fa10c;
extern "C" unsigned char g_100056d5[], g_10005545[], g_102e7688[];
extern "C" void *g_103f99c4, *g_103fa120, *g_103fa124, *g_103fa128;
extern "C" void *g_103fa118, *g_103fa11c, *g_103fa114, *g_103fa110;
extern "C" void *g_1003ac88, *g_1003adf8, *g_1003ae34;
extern "C" int tls_index;
extern "C" Tuple *g_103f9db8[], *g_103f9e60[];

enum STATETYPE { ST_NONE = 0, ST_BYREF = 1, ST_BAD = 2 };

struct tagSYM {
    char field_0[0xc];
    tagSYM *base, *nextEquiv;
    char field_14[0xc];
    unsigned long index;
    long size, offset;
};

struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

struct tagBV {
    void *head;
    unsigned char pool;
};

// Tuple fields accessed by WvmLoCorrectCBranch.
struct CBranchTuple {
    char pad0[8];
    int opcode;             // +0x08
    char pad1[3];
    unsigned char flags;    // +0x0f
    char pad2[0x34];
    unsigned short cond;    // +0x44
};

// @ 0x101f3f90 open frame: the original uses two EBP locals and calls WvmGetTypeSigSrc
void __fastcall WvmReplaceIntrinsic(Tuple *t, Tuple *sym)
{
    tagCORSIG *sig = WvmGetTypeSigSrc(t);
    if (!sig)
        return;
    Tuple *replacement = WvmMakeInstr(0x6a5, sym, 0);
    ReplaceSrc(t, t->src, replacement);
}

// @ 0x101f3270 open frame: the original uses TLS and several globals to look up a function descriptor symbol
tagSYMBOL *__fastcall WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag)
{
    (void)flag;
    if (!sym)
        return 0;
    return *(tagSYMBOL **)((char *)sym + 4);
}

// @ 0x101f3c10 open frame: the original aligns the stack and stores arguments in EBP locals
void __fastcall WvmLowerSymToTmp(Tuple *t, tagSYM *sym)
{
    (void)sym;
    void *srcsym = FindSrcSym(t);
    int value = *(int *)((char *)srcsym + 0x10);
    int kind = (value >> 12) & 0x1f;
    void *tmp = MakeTmpVar((void *)value);
    if (kind != 6 && kind != 7) {
        void *slot = _alloca(4);
        *(int *)slot = value;
        WvmMakeUnary(0x510, slot, tmp, (void *)0x101f3c10);
    } else {
        int low = value & 0xfff;
        WvmMakeIntConst(low, (void *)1, tmp, (void *)0x101f3c10);
    }
    Volatilize(t);
}

// @ 0x101f3320 open frame: the original aligns the stack and has a large switch over opcode classes
void __fastcall WvmLoOvCheck(tagFUNC *func, Tuple *t)
{
    (void)func;
    unsigned op = t->opcode;
    if (op >= 0x5a0 && op <= 0x5c0)
        return;
    WvmMakeInstr(0x695, t, 0);
}

// @ 0x101f3a30 open frame: the original aligns the stack and homes ECX
void __fastcall WvmLowerSrcIndir(Tuple *t, Tuple *src, int flag)
{
    (void)flag;
    int value = *(int *)((char *)src + 0x10);
    void *tmp = MakeTmpVar((void *)value);
    int kind = (value >> 12) & 0x1f;
    if (kind != 6 && kind != 7) {
        void *slot = _alloca(4);
        *(int *)slot = value;
        WvmMakeUnary(0x510, slot, tmp, (void *)0x101f3a30);
    } else {
        int low = value & 0xfff;
        WvmMakeIntConst(low, (void *)1, tmp, (void *)0x101f3a30);
    }
    Volatilize(t);
}

// @ 0x101f2930 open frame: the original homes ECX/EDX and uses stack arguments to choose a type
Tuple *__fastcall WvmChangeToSystemMath(Tuple *t, const unsigned short *name,
                                        int a, int b, int c, char *d)
{
    (void)name; (void)a; (void)b; (void)c; (void)d;
    void *slot = _alloca(4);
    *(int *)slot = 5;
    SymMakeTmpReg(slot);
    t->kind = 0xd;
    return t;
}

// @ 0x101f27f0 open frame: the original uses TLS, a struct temporary and several globals
Tuple *__fastcall WvmChangeToInterlocked(Tuple *t, const unsigned short *name, int flag, CorElementType et)
{
    (void)t; (void)name; (void)flag; (void)et;
    void *tls = *(void **)(*(char **)tls_index + 8);
    (void)tls;
    return t;
}

// @ 0x101f3430 open frame: the original has a 0x14-byte frame and uses FindUse/RemoveSrc/RemoveDst
void __fastcall WvmLoPopState(tagFUNC *func, Tuple *t)
{
    (void)func;
    void *found;
    Tuple *use = FindUse(t, &found);
    RemoveSrc(t, use);
    RemoveDst(t, *(Tuple **)((char *)t + 0x34));
}

// @ 0x101f3d80 open regalloc: the original returns STATETYPE and uses many EBP locals
STATETYPE __fastcall WvmProcessFindDef(Tuple *t, int state)
{
    if (!t)
        return ST_NONE;
    unsigned char *text = (unsigned char *)__NMSG_TEXT(0xee);
    WvmEmitVerifiableByrefError((const unsigned short *)text, (unsigned char)state);
    return ST_BYREF;
}

// @ 0x101f2a30 open regalloc: the original returns STATETYPE and has a large switch over opcodes
STATETYPE __fastcall WvmCheckGeneratingInstruction(Tuple *t, int state)
{
    (void)state;
    if (!t || !(t->flags & 1))
        return ST_NONE;
    unsigned op = t->opcode;
    if (op == 0x695 || op == 0x5c8 || op == 0x5d5 || op == 0x61a || op == 0x670 || op == 0x682)
        return ST_BYREF;
    return ST_NONE;
}

// @ 0x101f2d10 open frame: the original aligns the stack and calls assert() with a global
Tuple *__fastcall WvmGenerateRotate(Tuple *t, Tuple *a, Tuple *b, int count)
{
    (void)a; (void)b; (void)count;
    int base = ((TupleType &)t->type).BaseType();
    if (base != 1 && base != 2 && base != 4 && base != 8)
        assert(0x893, g_1003ac88);
    return t;
}

// @ 0x101f3ff0 open frame: the original has a 647-byte body with an EBP frame and a call to FgBuildFlowGraphMinimal
void __fastcall WvmStackAllocByRefReturnValues(tagFUNC *func)
{
    FgBuildFlowGraphMinimal(func);
}

// @ 0x101f3590 open frame: the original has a 743-byte body with a large switch over opcodes
void __fastcall WvmLoQuestion(tagFUNC *func, Tuple *t)
{
    (void)t;
    WvmLoStatement(func, t);
}

enum tagMEMPOOL { LivenessPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);

struct LiveOperand {
    void *vtable;
    LiveOperand *next;
    int opcode;
    unsigned char kind;
    char field_d[0xf];
    unsigned flags;
    int field_20;
    tagSYM *sym;

    // Returning the mask keeps the original AND after the shift (docs/codegen.md).
    unsigned symbolKind() const
    {
        unsigned mask = (1u << kind) & 6;
        if (!mask)
            return 0;
        return mask;
    }
};

struct LiveTuple {
    char field_0[0xd];
    unsigned char flags;
    char field_e[0xa];
    LiveTuple *prev;
    char field_1c[0x14];
    LiveOperand *src, *dst;
};

struct LiveArc {
    LiveArc *next;
    int field_4, field_8;
    tagBLOCK *target;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    LiveArc *successors;
    char field_10[0xc];
    LiveTuple *begin, *end;
    tagBV *gen, *kill, *liveIn, *liveOut;
};

struct LiveGraph { tagBLOCK *first; };
struct tagFUNC {
    int field_0, field_4;
    LiveGraph *graph;
};

static __forceinline tagBV *newLiveSet()
{
    tagBV *set = BvAllocPbv(LivenessPool);
    set->pool = LivenessPool;
    return set;
}

static __forceinline bool covers(tagSYM *sym, tagSYM *part)
{
    long start = part->offset;
    return sym->offset <= start && sym->size + sym->offset >= part->size + start;
}

static __forceinline bool overlaps(tagSYM *sym, tagSYM *part)
{
    return sym == part || (sym->offset < part->size + part->offset && part->offset < sym->size + sym->offset);
}

// A definition kills only wholly covered aliases. A use reads every overlapping alias.
static __forceinline void collectLocal(tagBLOCK *b, tagBV *tracked)
{
    tagBV *gen = b->gen = newLiveSet();
    tagBV *kill = b->kill = newLiveSet();
    b->liveIn = newLiveSet();
    b->liveOut = newLiveSet();
    for (LiveTuple *t = b->end->prev; t != b->begin; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (LiveOperand *dst = t->dst; dst; dst = dst->next) {
            if (!dst->symbolKind())
                continue;
            tagSYM *sym = dst->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv) {
                if (covers(dst->sym, s)) {
                    SbvClrBit(gen, s->index);
                    SbvSetBit(kill, s->index);
                }
            }
        }
        for (LiveOperand *src = t->src; src; src = src->next) {
            if (!src->symbolKind() || !(src->flags & 0x4000))
                continue;
            tagSYM *sym = src->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv)
                if (overlaps(s, src->sym))
                    SbvSetBit(gen, s->index);
        }
    }
    SbvCopy(b->liveIn, gen);
}

static __forceinline void updateUses(tagBLOCK *b, tagBV *live, tagBV *tracked)
{
    SbvCopy(live, b->liveOut);
    for (LiveTuple *t = b->end->prev; t != b->begin; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (LiveOperand *dst = t->dst; dst; dst = dst->next) {
            if (!dst->symbolKind())
                continue;
            tagSYM *sym = dst->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv)
                if (covers(dst->sym, s))
                    SbvClrBit(live, s->index);
        }
        for (LiveOperand *src = t->src; src; src = src->next) {
            if (!src->symbolKind())
                continue;
            unsigned flags = src->flags;
            if (!(flags & 0x4000) || !SbvTestBit(tracked, src->sym->base->index))
                continue;
            if (SbvTestBit(live, src->sym->index)) {
                src->flags = flags & ~0x4000;
                continue;
            }
            for (tagSYM *s = src->sym->base; s; s = s->nextEquiv)
                if (overlaps(src->sym, s))
                    SbvSetBit(live, s->index);
        }
    }
}

// @ 0x101f2390 open 98% frame: 0x20 local bytes instead of 0x24 and different offset reuse in the overlapping symbol checks
void __fastcall WvmCanonLiveness(tagFUNC *func, tagBV *tracked)
{
    tagBV *live = newLiveSet();
    tagBLOCK *b;
    for (b = func->graph->first; b; b = b->next)
        collectLocal(b, tracked);

    int changed;
    do {
        changed = 0;
        for (b = func->graph->first; b; b = b->next) {
            SbvFreeList(live);
            for (LiveArc *arc = b->successors; arc; arc = arc->next)
                SbvOr(live, arc->target->liveIn);
            if (!SbvCmp(live, b->liveOut)) {
                SbvCopy(b->liveOut, live);
                SbvMinus(live, b->kill);
                SbvOr(live, b->gen);
                SbvCopy(b->liveIn, live);
                changed = 1;
            }
        }
    } while (changed);

    for (b = func->graph->first; b; b = b->next)
        updateUses(b, live, tracked);
    SbvFree(live);
    for (b = func->graph->first; b; b = b->next) {
        SbvFree(b->gen);
        SbvFree(b->kill);
        SbvFree(b->liveIn);
        SbvFree(b->liveOut);
        b->gen = 0;
        b->kill = 0;
        b->liveIn = 0;
        b->liveOut = 0;
    }
}
