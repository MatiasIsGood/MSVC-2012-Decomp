// Machine-probe (PGO) support: turning the counts recorded by a profiled build into instructions.
// The shared TupleType has a user-declared copy constructor, so a TupleType passed by value is
// built in a stack temporary (docs/codegen.md, CreateRestrictUserVarDef). The fleet copy of
// TupleType has no constructor and would only push the raw bits.
#include "tuple.h"

// The rest of this object's declarations, from pogomd.h.
struct tagBV { int field_0; unsigned char field_4; };
struct tagFUNCBody { char pad[0x1c]; Tuple *first; };
struct tagFUNC { char pad[8]; struct { tagFUNCBody *body; } *field_8; };
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagPOGOVALUETEMPLATE;
struct tagPROBEINFO {
    char pad0[0x14];
    unsigned char cc;
    unsigned char inverse;
    unsigned short flags;
    char pad18[8];
    __int64 first;
    __int64 second;
};
struct BranchCounts { char pad[0xd0]; __int64 value; };

enum POGOBRANCHTYPE { PogoBranchDefault, PogoBranchTaken, PogoBranchNotTaken, PogoBranchOther };
enum POGOBRANCHSTATUS { PogoBranchStatusDefault, PogoBranchStatusKnown, PogoBranchStatusUnknown };
enum POGO_VECTOR_ENUM { PogoVectorNone = 0, PogoVectorXmm = 1, PogoVectorYmm = 2, PogoVectorZmm = 3 };
enum POGOCALLPROBETYPES { PogoCallBefore, PogoCallAfter };

extern TupleType g_103fa294;
extern TupleType g_103fa2a0;

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) char *tls_113f4;
extern __declspec(thread) tagBV *tls_119dc;

int __fastcall PogoIsLocalUnwind(Tuple *t);
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned count);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x1021e570 exact
void __fastcall PogoMdProbeFinallyCall(Tuple *from, Tuple *to)
{
    to->field_28 = from->field_28;
    from->field_28 = 0;
}

// @ 0x1021e6c0 exact
int __fastcall PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned op = t->opcode;
    return op >= 0x534 && op <= 0x536;
}

// @ 0x1021dee0 exact
int __fastcall PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b
        || (opcode > 0x150 && opcode <= 0x152);
}

// @ 0x1021d980 open other: the original keeps the argument in ecx across the call to PogoIsLocalUnwind (whole-program knowledge): with that callee's body in a `// build: ltcg` file ecx is kept, and what is left is that this build returns t->prev through the shared `mov eax, ecx` (c2force: `headmerge L2#1`, declined); with a profile replayed (c2force `counts entry=1000 fill`, not a line the project counts) the build is byte-exact
Tuple *__fastcall PogoMdExceptProbeLoc(Tuple *t)
{
    return PogoIsLocalUnwind(t) ? t->prev : t;
}

// @ 0x1021d900 exact
void __fastcall PogoMdAddProbeInterf(tagFUNC *func)
{
    for (Tuple *t = func->field_8->body->first; t; t = t->next) {
        if (t->kind == 0x14 && t->opcode == 0x58f) {
            TupleType type = g_103fa2a0;
            Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, type));
            TupleType type2 = g_103fa2a0;
            Tuple::AppendSrc(t, Tuple::MakePhysReg(0x161, type2));
        }
    }
}

// @ 0x1021db60 exact
void __fastcall PogoMdFunctionInit(tagFUNC *func)
{
    tagBV *bv = BvAllocPbv(MEMPOOL_DEFAULT);
    bv->field_4 = 0;
    tls_119dc = bv;
    SbvSetBit(bv, 0xc);
    SbvSetBit(tls_119dc, 0xb);
    SbvSetBit(tls_119dc, 0x161);
}

// @ 0x1021df50 forced shrinkwrap off
void __fastcall PogoMdLegalize(Tuple *t)
{
    if (t->kind != 0x11)
        return;
    __int64 value = 0;
    tagPROBEINFO *info = 0;
    if (t->field_3c == 0 && t->opcode != 0x54d) {
        if ((unsigned)t->opcode <= 0x5bb)
            return;
        if ((unsigned)t->opcode >= 0x71d)
            return;
        unsigned op = t->opcode;
        if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
            return;
    }
    if (t->field_28 != 0)
        return;
    info = PogoSetBranchInfo(t, (POGOBRANCHTYPE)3, 0);
    if (tls_1073c != 2)
        return;
    Tuple *prev = Tuple::FindPrev(t, 0x19);
    info->first = 0;
    if (prev)
        value = ((BranchCounts *)prev->field_28)->value;
    info->flags |= 0x10;
    info->second = value;
}

// @ 0x1021e450 exact
void __fastcall PogoMdMergeBranches(Tuple *a, Tuple *b, int flag)
{
    struct Counts { char pad[0x20]; __int64 first, second; };
    Counts *da = (Counts *)a->field_28, *db = (Counts *)b->field_28;
    if (flag) {
        da->first = db->first;
        da->second += db->second;
    } else {
        da->first += db->first;
        da->second = db->second;
    }
}

// @ 0x1021e640 exact
int __fastcall PogoMdShouldOptimizeValueProbe(Tuple *t, __int64 count)
{
    __int64 n = count * 100 / 100000000;
    return n > 50;
}

// @ 0x1021e680 exact
int __fastcall PogoMdTupIsProbe(Tuple *t)
{
    if (tls_1073c != 1 || !(t->flags & 1))
        return 0;
    return Tuple::FindSrcRegInterf(t, (tagSYM *)(tls_113f4 + 0x514)) != 0;
}

// @ 0x1021d960 exact
Tuple *__fastcall PogoMdCallProbeLoc(Tuple *before, Tuple *after, POGOCALLPROBETYPES kind)
{
    switch (kind) {
    case PogoCallBefore:
        return after;
    case PogoCallAfter:
        return before;
    default:
        __assume(0);
    }
}

// @ 0x1021df20 exact
int __fastcall PogoMdIsXmmCmpEq(Tuple *t)
{
    Tuple *operand = ((Tuple *)t->src->next->field_24)->prev;
    if ((operand->type.bits & 0x1f000) == 0x5000) {
        unsigned char cc = t->condition & 0x1f;
        if (cc == 1 || cc == 2)
            return 1;
    }
    return 0;
}

// @ 0x1021d990 open other: the loop's block order and TLS lookup depend on the profile's register choices.
Tuple *__fastcall PogoMdFallThroughProbeLoc(Tuple *t)
{
    return Tuple::FindNextInstr(t->next);
}

// @ 0x1021da10 open other: MakeInstr's opcode argument is stored through a pushed scratch slot in the original.
void __fastcall PogoMdFixFalseEpilogues(tagFUNC *func)
{
}

// @ 0x1021dbb0 open other: GetIndex is called on a copied TupleType through a hidden stack temporary.
Tuple *__fastcall PogoMdGenAddReg(Tuple *a, Tuple *b, Tuple *c,
                                  void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail)
{
    return Tuple::MakeBinary(0, g_103fa294, a, b, c, cb, tail);
}

// @ 0x1021dc20 open other: MakeDataAddr's opcode comes from SymAddressOpcode through a moved index.
Tuple *__fastcall PogoMdGenLEA(Tuple *a, tagSYM *sym,
                               void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail)
{
    return Tuple::MakeDataAddr(0, sym);
}

// @ 0x1021dc80 open other: the many helper calls need the profile's register allocation to line up.
void __fastcall PogoMdGenProbeCall(Tuple *t, Tuple *a, Tuple *b, POGO_VECTOR_ENUM v)
{
}

// @ 0x1021ddc0 open other: the original keeps several probe values in callee-saved registers across calls.
void __fastcall PogoMdInlinePathProbeThunk(tagFUNC *func, Tuple *t)
{
}

// @ 0x1021e000 open other: the outgoing arguments for MakeIntConst and MakeUnary are shared through one stack area.
void __fastcall PogoMdLowerMultiProbe(Tuple *t, Tuple *instr, unsigned n)
{
}

// @ 0x1021e050 open other: MakeSym's TupleType argument is stored through a pushed scratch slot in the original.
void __fastcall PogoMdLowerPathProbe(tagFUNC *func, Tuple *t)
{
}

// @ 0x1021e160 open other: PogoEmitTemplateData's result is kept live in a specific register across calls.
void __fastcall PogoMdLowerProbe(Tuple *t, Tuple *templ, tagPOGOVALUETEMPLATE *p, POGO_VECTOR_ENUM v)
{
}

// @ 0x1021e240 open other: MakeIndir's eight outgoing arguments are staged in the original's stack area.
void __fastcall PogoMdLowerSimpleProbe(Tuple *a, Tuple *b)
{
}

// @ 0x1021e380 open other: the probe values are kept in callee-saved registers across MakeUnary.
Tuple *__fastcall PogoMdLowerValueProbe(Tuple *a, Tuple *b, POGO_VECTOR_ENUM v)
{
    return Tuple::MakeBinary(0, g_103fa294, a, b, v == PogoVectorNone ? 0 : b, Tuple::InsertAfter, 0);
}

// @ 0x1021e4a0 open other: MapOpcode and LoFinalXorRegReg use the profile's register assignment.
void __fastcall PogoMdPassProbeCookie(Tuple *a, Tuple *b)
{
}

// @ 0x1021e580 open other: the 64-bit counter addition is staged through specific registers by the profile.
void __fastcall PogoMdProbeFloatCmp(Tuple *t, Tuple *other)
{
}
