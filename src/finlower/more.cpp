// More final-lowering helpers (finlower.obj).
#include "fleet/tuple_t138.h"
#include "accessors.h"

CHECKED_READ(field_38)

CHECKED_READ(dst)

struct tagSYM { char pad[8]; unsigned char field_8; char pad9[3]; int field_c; char pad10[0xc]; int field_18; char pad1c[8]; int field_24; };
struct tagFUNC { char pad[0x70]; int field_70; };

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_113f4;
extern __declspec(thread) int tls_dd08;
extern int BGIEnabled;
extern TupleType g_103fa64c;
extern TupleType g_103fa65c;
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *MakeIntConst(int ty);
unsigned __fastcall GetArgAreaOffset(tagFUNC *func);
int __fastcall FixIval(int lo, int hi);
__int64 __fastcall allshl(__int64 a, unsigned shift);
int __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned cc);
int __fastcall LoCheckCCLiveness(Tuple *t);
void __fastcall LoFinalOptimizeRet(Tuple *t);
char __fastcall StackHasOnlyArgumentArea(tagFUNC *func);
int __fastcall HasBranchLabel(Tuple *t);
int __fastcall FgFixInvertedBranches(Tuple *t);
void *__fastcall StkGetOverlayedSyms(tagFUNC *func);
void __fastcall MscCollectRegsKilledByTailcall(tagFUNC *func, Tuple *t);
void __fastcall TransferSrcs(Tuple *dst, Tuple *src);
int __fastcall HasVolatile(Tuple *t);
int __fastcall LoCheckCallRetToJmp(Tuple *t, void *out1, void *out2);
int __fastcall csize(Tuple *t);
int __fastcall Volatilize(Tuple *t, int n);
unsigned __fastcall GetParameter(tagFUNC *func, unsigned n);
Tuple *__fastcall Tuple_MakeSym(unsigned op, tagSYM *sym);
extern unsigned char RegAttrib[];
extern unsigned char SymExtractOpcode[];
extern int DebugCallSiteInfo;
extern char *g_103fa64c_sym;

// @ 0x1016dad0 open 85% other: the profile-driven scan of the argument list is not reproduced here.
Tuple *__fastcall ArgumentIsSameSlotParameter(tagFUNC *func, Tuple *arg)
{
    unsigned kind = 1u << arg->kind;
    if ((kind & 6) == 0 || !arg->reg)
        return 0;
    Tuple *p = (Tuple *)((char *)func + 0x18);
    if (!p || p->kind == KIND_LABEL)
        return 0;
    if (p->flags & TUPLE_IS_INSTR) {
        if (!Tuple::FindDstRegInterf(p, (tagSYM *)arg->reg))
            p = p->src;
    }
    while (p) {
        unsigned short a = p->line ^ arg->line;
        if ((a & 0xfff) == 0 && p->opcode == 0x13b) {
            Tuple *s = p->src;
            if (s && s->kind == 2 && s->sym->field_8 == 5 &&
                GetArgAreaOffset(func) == (unsigned)Read_field_38(p))
                return p;
        }
        p = p->src;
    }
    return 0;
}

// @ 0x101a4dd0 open other: the source-level symbol liveness test does not reproduce the profile's block order.
int __fastcall LoFinalAddSubToIncDecWithLiveCCIsOk(Tuple *t, tagSYM *sym)
{
    char *regbase = (char *)tls_113f4 + 0x89e4;
    Tuple *dst = Tuple::FindDstRegInterf(t, (tagSYM *)regbase);
    if (!dst)
        return 0;
    unsigned k = 1u << dst->kind;
    if ((k & 6) == 0)
        return 0;
    tagSYM *dict = dst->sym;
    if (!dict->field_18 || dict->field_c != sym->field_c)
        return 0;
    Tuple *use;
    if (!Tuple::FindUseSym(t, sym, &use))
        return 0;
    if (!(use->flags & TUPLE_IS_INSTR) || use->opcode != 0xff)
        return 0;
    unsigned cc = use->condition & 0x1f;
    if (cc == 2)
        return 1;
    return cc == 1;
}

// @ 0x10141f30 open other: the register/type rewrite path differs in order from the original.
void __fastcall LoFinalXorRegReg(Tuple *t, int setCC)
{
    t->opcode = MapOpcode(0x2b5);
    Tuple *dst = t->dst;
    unsigned k = 1u << dst->kind;
    if ((k & 6) == 0 || dst->sym->field_8 != 3 || dst->kind != 1)
        return;
    Tuple *src = (Tuple *)dst->reg;
    if (!src || src->kind != 1 || src->reg)
        return;
    if ((dst->line & 0xfff) != (unsigned)dst->sym->field_24)
        return;
    Tuple *old = t->src;
    if (old) {
        Tuple::ReplaceAndUnlinkSrc(t, old, dst);
        Tuple::Free(old);
    }
    Tuple::PrependSrc(t, dst);
    if (setCC)
        Tuple::CCSetUse(t);
}

// @ 0x101a3a80 open 66% other: the BGI branch and the const-rewrite path are not byte-identical.
int __fastcall LoFinalLEAtoMOV(Tuple *t)
{
    Tuple *src = t->src;
    if (!src || !src->field_38)
        return 0;
    if (src->field_22 & 0xf)
        return 0;
    Tuple *s0 = src->src;
    if (!s0 || Read_dst(src))
        return 0;
    if (BGIEnabled) {
        if (!s0 && !Read_dst(src)) {
            t->opcode = MapOpcode(0x13b);
            Tuple *c = MakeIntConst(0);
            Tuple::ReplaceSrc(t, src, c);
        }
        return 1;
    }
    Tuple *reg = Read_dst(src);
    if (!reg)
        reg = s0;
    if (reg->kind != KIND_REG)
        return 0;
    if (reg->reg != Read_dst(t)->reg) {
        t->opcode = MapOpcode(0x13b);
        Tuple::AppendSrc(t, reg, reg);
        Tuple::RemoveSrc(t, src);
        return 1;
    }
    Tuple::Remove(t->src->src, 0);
    return 1;
}

void __fastcall TrySignBitTestPeep(Tuple *t);

void __fastcall LoTestToBitTestPeep(Tuple *t);

void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *func);

bool __fastcall LoFinalTryCallRetToJmp(Tuple *t, tagFUNC *func);
