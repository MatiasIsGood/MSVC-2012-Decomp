// SSA alias analysis: rewriting of aliased definitions, push of new definitions,
// range checks and the rename-stack initialisation.
#include "tuple.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
enum tagMEMPOOL { MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18 };
struct tagBV { char pad[4]; unsigned char field_4; };
extern tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
extern void __fastcall freemem(tagMEMPOOL pool);
extern unsigned __fastcall MapOpcode(unsigned op);
extern void __fastcall set_ssa_DefNo(Tuple *t, unsigned no);
extern void __fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *def);

// The fields of a tuple the rewriting code uses, below the published layout.
struct SsaTuple { char pad[0x18]; Tuple *def18; };
struct SsaBlock {
    char pad[0x18];
    unsigned flags18;
    char pad1c[0x9c - 0x1c];
    void *bv9c;
    char pad2[0xac - 0xa0];
    unsigned keyAC;
    char pad3[0xb8 - 0xb0];
    unsigned bitB8;
    SsaBlock *next;
};
struct SsaFuncNode { SsaFuncNode *next; char pad[0x14]; unsigned flags; };
struct tagFUNC { char pad[8]; SsaFuncNode *field_8; };
struct SsaFuncBlock { char pad[8]; Tuple *first; int field_c; };
struct tagOPTRENAME { int state; int field_4; Tuple *field_8; int field_c; int field_10; };
enum SSA_CONTEXT { SSA_CONTEXT_1 = 1, SSA_CONTEXT_2 = 2 };
enum SSACLASS { SSACLASS_ONE = 1 };

extern __declspec(thread) void *tls_11480;
extern __declspec(thread) void *tls_11484;
extern __declspec(thread) void *tls_11488;
extern __declspec(thread) void *tls_1148c;
extern __declspec(thread) void *tls_11490;
extern __declspec(thread) void *tls_11494;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) int tls_1149c;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114a4;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) void **tls_114c0;
extern __declspec(thread) void **tls_114c4;
extern int NoCodeGenPass;
extern int g_103f3394;

int SsaOptHshLeaf(Tuple *t);
int FbvTestBit(void *bv, unsigned bit);
int SbvTestBit(void *bv, unsigned bit);
Tuple *__fastcall SsaDetermineRewrittenDef(Tuple *t, Tuple *owner, Tuple **p, Tuple **out);
Tuple *__fastcall SsaRewriteRval(Tuple *t, Tuple *a, Tuple *b, int hash);
Tuple *__fastcall SsaRewritePhiLval(Tuple *t, Tuple **a, int hash, Tuple *out);
Tuple *__fastcall SsaRewriteNonPhiLval(Tuple *t, Tuple **a, int hash, Tuple *out);
void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash);
void __fastcall SsaRealloc(int extra, int which);
Tuple *__fastcall MakePhi(TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
void __fastcall AppendDst(Tuple *t, Tuple *dst);
void __fastcall AppendSrc(Tuple *t, Tuple *a, Tuple *b);
void __fastcall SsaMarkIndirPhi(Tuple *phi, Tuple *block);
void __fastcall SsaOptPutPhiInTupleStream(tagBLOCK *block, Tuple *phi, tagOPTRENAME *ren, SSACLASS cls);
void __fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash, tagBLOCK *block);
Tuple *__fastcall Copy(Tuple *t, int pool);

// @ 0x1008f200 open layout: the phi-selection checks sit in a cold section in the original
void __fastcall SsaGoptCseWithPhi(tagBLOCK *block, Tuple *t1, Tuple *t2, tagOPTRENAME *ren)
{
    Tuple *def = ren->field_8;
    if ((def->field_14 & 3) != 2) {
        t2->set_ssa_DefNo(0);
        t2->field_14 &= ~3;
        return;
    }
    Tuple *other = ((SsaTuple *)def)->def18;
    if (other->opcode != 0x529)
        return;
    int kind = t2->kind;
    if (NoCodeGenPass) {
        if (kind != 1 && kind != 2)
            return;
        Tuple *sym = ((SsaTuple *)t2)->def18;
        if (!(sym->field_14 & 4) && !(sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6))
            return;
        if (sym->kind == 6 && !(sym->field_e & 2) && !(sym->condition & 0x80))
            return;
    }
    if (kind == 2) {
        Tuple *sym = ((SsaTuple *)t2)->def18;
        if (!sym->type.bits)
            return;
        SsaOptPushDefRename(t1, SSA_CONTEXT_2, t2, ren->field_c, block);
    }
}

// @ 0x10158400 open schedule: MakeUnary's block is ordered differently after the opcode map
Tuple *__fastcall SsaRewriteRval(Tuple *t, Tuple *a, Tuple *b, int hash)
{
    Tuple *copy = Tuple::Copy(b, 0);
    copy->set_ssa_DefNo(0);
    copy->field_14 &= ~3;
    ((SsaTuple *)copy)->def18 = b;
    ReplaceAndUnlinkSrc(t, a, copy);
    if (t->opcode == 0x512) {
        t->opcode = MapOpcode(0x510);
        TupleType ty;
        ty.bits = (unsigned)b;
        Tuple *res = Tuple::MakeUnary(0x512, ty, (Tuple *)b->type.bits, a, Tuple::InsertBefore, t);
        ((SsaTuple *)a)->def18 = res;
        SsaOptPushDef(res, SSA_CONTEXT_2, b, hash);
    }
    return b;
}

// @ 0x10158770 open schedule: the rewritten-def and hash arguments are placed differently on the stack
Tuple *__fastcall SsaRewriteAliasedDef(Tuple *t, Tuple **p)
{
    Tuple *def = ((SsaTuple *)t)->def18;
    Tuple *out = 0;
    Tuple *r = SsaDetermineRewrittenDef(def, t, p, &out);
    if (r)
        return r;
    int hash = SsaOptHshLeaf(out);
    if (def->opcode == 0x529)
        return SsaRewritePhiLval(def, p, hash, out);
    if ((t->field_14 & 3) == 2)
        return SsaRewriteNonPhiLval(def, p, hash, out);
    return SsaRewriteRval(def, (Tuple *)p, out, hash);
}

// @ 0x10158480 open layout: the cold push-def checks live in a separate section in the original
void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *def, int hash)
{
    if (ctx == SSA_CONTEXT_1) {
        if (!(t->flags & 1) && def->kind != 0x17 && ((SsaTuple *)t)->def18) {
            Tuple *prev = ((SsaTuple *)t)->def18;
            if ((prev->field_14 & 3) == 2) {
                Tuple *prevdef = ((SsaTuple *)prev)->def18;
                if (prevdef->opcode != 0x529)
                    ((SsaTuple *)t)->def18 = 0;
            } else {
                SsaRealloc(tls_114a8, 1);
            }
        }
    }
    if ((t->field_14 & 3) == 0) {
        ++tls_114dc;
        set_ssa_DefNo(t, tls_114dc);
        t->field_14 ^= (t->field_14 ^ (int)ctx) & 3;
        if (ctx == SSA_CONTEXT_2) {
            ((SsaTuple *)t)->def18 = def;
            if ((unsigned)tls_114dc >= (unsigned)tls_114a8)
                SsaRealloc(tls_114a8, 1);
            ((Tuple **)tls_11488)[t->field_14 >> 2] = def;
        }
    }
}

// @ 0x1017b860 open schedule: the two bit-vector tests and the loop back-edge are ordered differently
bool __fastcall SsaIsIndirRangeChecked(Tuple *t, tagBLOCK *b, unsigned n, bool flag)
{
    SsaBlock *cur = (SsaBlock *)b;
    unsigned key = cur->keyAC;
    for (;;) {
        if ((cur->flags18 & 0x10) || cur->keyAC != key) {
            unsigned bit = cur->bitB8;
            if (!FbvTestBit(cur->bv9c, bit)) {
                cur = cur->next;
                if (cur)
                    continue;
                return false;
            }
            if (SbvTestBit(tls_114c4[bit], n))
                return true;
            if (flag == false && SbvTestBit(tls_114c0[bit], n))
                return true;
            return false;
        }
        unsigned bit = cur->bitB8;
        if (SbvTestBit(tls_114c4[bit], n))
            return true;
        if (flag == false && SbvTestBit(tls_114c0[bit], n))
            return true;
        return false;
    }
}

// @ 0x1018e2a0 forced shrinkwrap off; order 0 31 < 32
void SsaOptRenameInit(tagFUNC *func, int n)
{
    freemem(MEMPOOL_18);
    tagBV *bv = BvAllocPbv(MEMPOOL_17);
    bv->field_4 = 0x17;
    tls_11480 = bv;
    unsigned size = 0x34c;
    tls_11490 = getmem(0x17, size);
    tls_1148c = getmem(0x17, size);
    tls_11494 = getmem(0x17, size);
    tls_11488 = getmem(0x17, (unsigned)tls_114a8 * 4);
    tls_114dc = 0;
    tls_1149c = 0;
    tls_114a0 = 0;
    tls_114a4 = 0;
    SsaFuncNode *node = func->field_8;
    while ((node = node->next) != 0) {
        *(unsigned *)((char *)node + 0x18) &= ~1u;
    }
}

// @ 0x10112580 open schedule: the constant and phi tuples are built in a different order
void __fastcall SsaOptInstantiateHshNoPhi(tagBLOCK *block, tagBLOCK *other, tagOPTRENAME *ren, SSACLASS cls)
{
    Tuple *first = ((SsaFuncBlock *)block)->first;
    Tuple *phi = 0;
    Tuple *def = ((SsaTuple *)first)->def18;
    if (def && def->opcode == 0x529) {
        TupleType ty;
        ty.bits = (unsigned)def->field_14;
        phi = MakePhi(ty, def, 0);
    }
    TupleType cty;
    cty.bits = (unsigned)g_103f3394;
    Tuple *c = MakeIntConst(cty, ((SsaFuncBlock *)block)->field_c);
    ((SsaTuple *)phi)->def18 = (Tuple *)ren;
    c->field_14 = 0;
    ((SsaTuple *)c)->def18 = phi;
    AppendDst(phi, c);
    SsaMarkIndirPhi(phi, first);
    Tuple *p = ren->field_8;
    while (p) {
        Tuple *dup = Copy(p, 0);
        dup->field_14 = 0;
        ((SsaTuple *)dup)->def18 = 0;
        AppendSrc(phi, dup, c);
        p = p->next;
    }
    SsaOptPutPhiInTupleStream(block, phi, ren, cls);
}
