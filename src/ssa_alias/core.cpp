// SSA alias analysis: the renaming-state bookkeeping and the decision walks
// that share it.  The thread's block is one object; members are named after
// their byte offsets in it.  These functions are reconstructions: each is
// marked open with the reason it does not yet match byte for byte.
#include "fleet/tuple_s011.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(next)

enum SSACLASS { SSA_ONE = 1, SSA_TWO = 2, SSA_THREE = 3 };

struct tagBV;
struct tagFUNC;
struct tagBLOCK;
struct MEMALLO;
struct pool_header;
struct tagOPTRENAME;
struct tagSYM;

// An entry on one of the rename stacks.  The first word is the union key and
// the byte at 8 is the kind of the operand it stands for.
struct RenameNode {
    int field_0;
    int field_4;
    unsigned char kind;                               // 8
    unsigned char flags;                              // 9
    unsigned char field_a;                            // a
    unsigned char field_b;                            // b
    void *field_c;                                    // c
    int field_10;                                     // 10
    int field_14;                                     // 14
    RenameNode *next;                                 // 18
    int field_1c;
    int field_20;                                     // 20
    unsigned char pad[0x20];                          // 24..43
    unsigned char field_44;                           // 44
};

// The compiler's thread-local working state for SSA alias analysis.
struct SsaState {
    unsigned char pad_000[0x1e8];
    unsigned renameStack[5];                          // 1e8
    unsigned char pad_1[0x4b0 - 0x1fc];
    unsigned field_4b0;                               // 4b0
    unsigned char pad_2[0x56c - 0x4b4];
    unsigned field_56c;                               // 56c
    unsigned char pad_3[0x628 - 0x570];
    unsigned field_628;                               // 628
    unsigned char pad_4[0xdc50 - 0x62c];
    unsigned field_dc50;                              // dc50
    unsigned char pad_5[0xf5b4 - 0xdc54];
    unsigned char field_f5b4;                         // f5b4
    unsigned char pad_6[0x113f4 - 0xf5b5];
    void *field_113f4;                                // 113f4
    unsigned char pad_7[0x11458 - 0x113f8];
    void *indirect58;                                 // 11458
    unsigned char pad_7a[0x11460 - 0x1145c];
    void *table11460;                                 // 11460
    void *killObjects;                                // 11464
    void *table11468;                                 // 11468
    unsigned char pad_8[0x11474 - 0x1146c];
    void *bv11474;                                    // 11474
    void *bv11478;                                    // 11478
    void *bv1147c;                                    // 1147c
    void *table11480;                                 // 11480
    void *table11484;                                 // 11484
    void **table11488;                                // 11488
    unsigned char pad_8a[0x11490 - 0x1148c];
    void *table11490;                                 // 11490
    unsigned char pad_9[0x11498 - 0x11494];
    int count11498;                                   // 11498
    unsigned char pad_10[0x114a0 - 0x1149c];
    int count114a0;                                   // 114a0
    unsigned char pad_11[0x114a8 - 0x114a4];
    int count114a8;                                   // 114a8
    int count114ac;                                   // 114ac
    unsigned char pad_12[0x114b8 - 0x114b0];
    int field114b8;                                   // 114b8
    unsigned char pad_12a[0x114c0 - 0x114bc];
    void **indirBv;                                   // 114c0
    void **indirBv2;                                  // 114c4
    int fwdCount;                                     // 114c8
    int *fwdSizes;                                    // 114cc
};

extern __declspec(thread) SsaState tls_0;

// The original declares this as a class template instance, which changes its
// public name; mirror that so the reference in the build has the same name.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T v; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern unsigned char RegAttrib[];
extern int BIT_masks[];
extern int g_100013b4[];

extern "C" void *__fastcall getmem(int fixed, unsigned size);
void __fastcall freelst(MEMALLO *m, pool_header *p);
tagBV *__fastcall BvAllocPbv(int pool);
void __fastcall SbvSetBit(void *bv, unsigned bit);
int __fastcall SbvTestBit(void *bv, unsigned bit);

struct tagBV { int count; int bits[2]; };
tagBV *__fastcall SbvAlloc();

// Declarations of the neighbours that are defined elsewhere in the DLL.
tagOPTRENAME *__fastcall SsaGoptPopDef(Tuple *a, Tuple *b, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaGoptPopTup(Tuple *t, tagBLOCK *block);
void __fastcall SsaOptPushDefRename(Tuple *t, int ctx, Tuple *t2, int hash, tagBLOCK *block);
int __fastcall SsaOptHshLeaf(Tuple *t);
int __fastcall SsaDetermineIndirBucket(Tuple *t);
int __fastcall SsaOptLookupIndir(Tuple *t);
int __fastcall SsaDetermineRewrittenDef(Tuple *a, Tuple *b, Tuple **out1, Tuple **out2);
void __fastcall SsaPartiallyAvailable(tagFUNC *func);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);
tagSYM *__fastcall SsaOptUnaliasedScalarSym(Tuple *t);
Tuple *__fastcall Copy(Tuple *t, int flag);
void __fastcall set_ssa_DefNo(Tuple *t, int no);
void __fastcall MakeReg(Tuple *t, int reg);
Tuple *__fastcall MakeRho(Tuple *t, int reg);
unsigned __fastcall MakeSym(Tuple *t, int sym);
void __fastcall AppendDst(Tuple *a, Tuple *b);
void __fastcall AppendSrc(Tuple *a, Tuple *b);
void __fastcall RemoveDst(Tuple *a, Tuple *b);
void __fastcall Remove(Tuple *a, Tuple *b);
int __fastcall QuerySideEffectHelper(Tuple *t, int flag);

static inline RenameNode *defOf(RenameNode *n)
{
    return (n->field_14 & 3) ? n : (RenameNode *)n->field_14;
}

// @ 0x1005ff90 open regalloc: the build uses fs:[0] for the TLS base where the original uses fs:[0x2c], loads the 0x18 constant into a different register, and does not keep the ebp frame; the resets themselves are all present
void __fastcall SsaResetRenameStacks(SSACLASS cls)
{
    freelst((MEMALLO *)cls, (pool_header *)tls_0.renameStack);
    tls_0.renameStack[0] = 0;
    tls_0.renameStack[2] = 0;
    tls_0.renameStack[1] = 0;
    tls_0.renameStack[4] = 0;
    tls_0.renameStack[3] = 0;
    tls_0.field_4b0 = 0;
    tls_0.field_56c = 0;
    tls_0.field_628 = 0;
    if (cls == SSA_THREE) {
        tls_0.killObjects = getmem(0x18, tls_0.count114ac * 4);
        tls_0.table11460 = 0;
        tls_0.table11468 = 0;
    } else if (cls == SSA_ONE) {
        tls_0.killObjects = 0;
        tls_0.table11460 = getmem(0x18, tls_0.count11498 * 4);
    } else {
        tls_0.killObjects = getmem(0x18, tls_0.count114ac * 4);
        tls_0.table11460 = getmem(0x18, tls_0.count11498 * 4);
        tls_0.table11468 = getmem(0x18, tls_0.count11498 * 4);
    }
    tls_0.table11484 = getmem(0x18, tls_0.count114a8 * 4);
    if (cls == SSA_THREE) {
        tagBV *bv = BvAllocPbv(0x18);
        *(unsigned char *)((char *)bv + 4) = 0x18;
        tls_0.bv11474 = bv;
        tls_0.bv11478 = 0;
        tls_0.bv1147c = 0;
    } else if (cls == SSA_ONE) {
        tls_0.bv11474 = 0;
        tagBV *bv = BvAllocPbv(0x18);
        *(unsigned char *)((char *)bv + 4) = 0x18;
        tls_0.bv11478 = bv;
    } else {
        tagBV *a = BvAllocPbv(0x18);
        *(unsigned char *)((char *)a + 4) = 0x18;
        tagBV *b = BvAllocPbv(0x18);
        *(unsigned char *)((char *)b + 4) = 0x18;
        tagBV *c = BvAllocPbv(0x18);
        *(unsigned char *)((char *)c + 4) = 0x18;
        tls_0.bv11474 = a;
        tls_0.bv11478 = b;
        tls_0.bv1147c = c;
    }
}

// @ 0x101696d0 open layout: the build's hot/cold split and the register used for the pop table differ from the original's profiled layout
tagOPTRENAME *__fastcall SsaGoptPopDef(Tuple *a, Tuple *b, tagBLOCK *block)
{
    (void)a; (void)block;
    unsigned char k = b->kind;
    RenameNode **table;
    if (!NoCodeGenPass.v) {
        if (k == 1) {
            int idx = b->field_14 >> 2;
            int sym = ((int *)tls_0.table11488)[idx];
            RenameNode *node = ((RenameNode **)tls_0.killObjects)[sym];
            tagOPTRENAME *result = (tagOPTRENAME *)node;
            ((RenameNode **)tls_0.killObjects)[sym] = node->next;
            return result;
        }
        if (k != 2)
            return 0;
        RenameNode *src = (RenameNode *)b->field_24;
        RenameNode *base = (RenameNode *)src->field_c;
        if (base->field_10)
            return 0;
        if (src->kind != 3) {
            if (src->kind != 4 && src->kind != 5 && src->kind != 6)
                return 0;
            if (src->kind == 4 && !(src->flags & 2))
                return 0;
            if (src->kind == 6 && !(src->field_a & 0x80))
                return 0;
        }
        if (k == 1) {
            table = (RenameNode **)tls_0.indirect58;
        } else {
            RenameNode *reg = (RenameNode *)b->field_24;
            if (reg->field_14 & 4)
                table = (RenameNode **)tls_0.indirect58;
            else if ((b->flags & 1) || k == 5 || k == 7)
                table = (RenameNode **)tls_0.table11468;
            else
                table = (RenameNode **)tls_0.table11460;
        }
    } else {
        if (k != 1 && k != 2)
            return 0;
        RenameNode *reg = (RenameNode *)b->field_24;
        if (k == 2 && (reg->field_14 & 4)) {
            table = (RenameNode **)tls_0.indirect58;
        } else {
            table = (RenameNode **)tls_0.table11460;
        }
    }
    int idx = b->field_28;
    RenameNode *node = table[idx];
    tagOPTRENAME *result = (tagOPTRENAME *)node;
    table[idx] = node->next;
    return result;
}

// @ 0x1005e540 open other: the walk over a tuple's source list and the SsaOptPushDefRename calls are reconstructed, but the two class branches and their cold opcode tests do not get the original's code
void __fastcall SsaLoptPushEntryTup(Tuple *t, tagBLOCK *block, SSACLASS cls)
{
    for (Tuple *p = t->src; p; p = p->next) {
        if (!(p->flags & 1))
            continue;
        unsigned char kind = p->kind;
        if (kind == 0x15)
            continue;
        if (kind == 0x14 && (p->opcode == 0x555 || p->opcode == 0x54e || p->opcode == 0x54c ||
            p->opcode == 0x547 || p->opcode == 0x54d || p->opcode == 0x577 ||
            p->opcode == 0x574 || p->opcode == 0x58f || p->opcode == 0x583))
            continue;
        unsigned h = 1u << kind;
        if (!(h & 0x66))
            continue;
        if (!NoCodeGenPass.v) {
            if (kind == 2) {
                RenameNode *src = (RenameNode *)p->field_24;
                if (!src->field_c || ((RenameNode *)src->field_c)->field_10)
                    continue;
                if (src->kind != 5)
                    continue;
            }
        } else {
            if (kind == 1) {
                RenameNode *u = (RenameNode *)p->field_28;
                if (!u || u->kind != 1 || !(RegAttrib[u->field_20 * 4] & 4))
                    continue;
            }
            if (kind == 2) {
                RenameNode *src = (RenameNode *)p->field_24;
                if (!src->field_c || ((RenameNode *)src->field_c)->field_10)
                    continue;
            }
        }
        SsaOptPushDefRename(p, 1, p, SsaOptHshLeaf(p), block);
    }
}

int __fastcall SsaCmpOpLeafs(Tuple *a, Tuple *b);

// @ 0x1008ea10 open other: the recursive web walk and the two bit-vector tables are reconstructed, but the cold allocation path and the order of the bit tests differ
int __fastcall SsaMarkWeb(Tuple *t, tagBV *bv)
{
    if (*(unsigned char *)((char *)t + 0x24))
        return 1;
    if (*(unsigned char *)((char *)t + 0x25))
        return 0;
    int bit = *(int *)((char *)t->block + 0xb8);
    int word = bit & ~0x3f;
    tagBV *vec = bv;
    if (!vec || vec->count < (unsigned)word) {
        tagBV *grown = SbvAlloc();
        grown->count = word;
        grown->bits[0] = vec ? vec->bits[0] : 0;
        grown->bits[1] = vec ? vec->bits[1] : 0;
        vec = grown;
    } else if (vec->count == (unsigned)word) {
        tagBV *grown = SbvAlloc();
        grown->count = word;
        grown->bits[0] = vec->bits[0];
        grown->bits[1] = vec->bits[1];
        vec = grown;
    }
    int off = bit & 0x3f;
    if ((BIT_masks[off] & vec->bits[0]) || (g_100013b4[off] & vec->bits[1]))
        return 0;
    BIT_masks[off] |= vec->bits[0];
    g_100013b4[off] |= vec->bits[1];
    for (Tuple *src = t->src; src; src = src->next) {
        RenameNode *n = (RenameNode *)src->field_24;
        if (!n || (n->field_14 & 3) != 2)
            continue;
        RenameNode *def = n->next;
        if (!def || def->field_0 != 0x529)
            continue;
        if (SsaMarkWeb((Tuple *)def, bv))
            return 1;
    }
    *(unsigned char *)((char *)t + 0x24) = 1;
    return 1;
}

// @ 0x1017bc80 open other: the two indirection tables and the per-block walk are reconstructed, but the SsaDetermineIndirBucket/SsaOptLookupIndir calls and the bit setting do not get the original's registers
void __fastcall SsaBuildIndirBvs(tagFUNC *func)
{
    int n = tls_0.field_dc50;
    tls_0.indirBv = (void **)getmem(8, n * 4);
    tls_0.indirBv2 = (void **)getmem(8, n * 4);
    for (int i = 0; i < n; ++i) {
        tagBV *a = BvAllocPbv(8);
        *(unsigned char *)((char *)a + 4) = 8;
        tls_0.indirBv[i] = a;
        tagBV *b = BvAllocPbv(8);
        *(unsigned char *)((char *)b + 4) = 8;
        tls_0.indirBv2[i] = b;
    }
    for (Tuple *t = *(Tuple **)((char *)func + 8); t; t = t->next) {
        if (*(int *)((char *)t->block + 0xb8) == -1)
            continue;
        for (Tuple *instr = *(Tuple **)((char *)t->block + 0x1c);
             instr != *(Tuple **)((char *)t->block + 0x20); instr = instr->next) {
            if (!(instr->flags & 1) || instr->opcode != 0x529)
                continue;
            int count = 0;
            for (Tuple *src = (Tuple *)instr->field_24; src; src = src->next) {
                ++count;
                if (src->kind == 6)
                    break;
            }
            SsaDetermineIndirBucket(instr);
            int idx = SsaOptLookupIndir(instr);
            if (idx == -1)
                continue;
            void *bv = (count == 1) ? tls_0.indirBv2[*(int *)((char *)t->block + 0xb8)]
                                    : tls_0.indirBv[*(int *)((char *)t->block + 0xb8)];
            SbvSetBit(bv, idx);
        }
    }
}

int __fastcall SsaDetermineRewrittenDef(Tuple *a, Tuple *b, Tuple **out1, Tuple **out2);

void __fastcall SsaPostPass(tagFUNC *func, int arg1, int arg2);

// @ 0x10169320 open other: the forward-vector pass over a block's instructions and the recursive successor walk are reconstructed, but the opcode sets and the cold block for register operands differ
void __fastcall SsaComputeForwardVectSizes(tagBLOCK *block)
{
    if (!tls_0.fwdCount)
        return;
    for (Tuple *t = *(Tuple **)((char *)block + 0x1c);
         t != *(Tuple **)((char *)block + 0x20); t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned char k = t->kind;
        if (k == 0x15 || *(unsigned char *)((char *)t + 0x25) == 0x12)
            continue;
        if (k == 1) {
            RenameNode *u = (RenameNode *)t->field_28;
            if (u && u->kind == 1 && (RegAttrib[u->field_20 * 4] & 4))
                continue;
        }
        for (Tuple *src = t->src; src; src = src->next) {
            unsigned char sk = src->kind;
            if (!(sk == 3 || sk == 4 || sk == 6))
                continue;
            int d = ((RenameNode *)src->field_24)->field_14 >> 2;
            ++tls_0.fwdSizes[d * 3 + 1];
        }
    }
    for (tagBLOCK *succ = *(tagBLOCK **)((char *)block + 0xc); succ; succ = *(tagBLOCK **)succ) {
        unsigned char *mark = (unsigned char *)*(void **)((char *)succ + 0xc);
        if (!(mark[0x18] & 1)) {
            mark[0x18] |= 1;
            SsaComputeForwardVectSizes(succ);
        }
    }
}

// @ 0x1016f160 open 64% other: the aliased-end walk over a function's blocks, the RegAttrib test and the RemoveDst/Remove calls are reconstructed, but the two cold opcode tables do not match
void __fastcall SsaOptimizeAliasedEnd(tagFUNC *func)
{
    for (Tuple *blk = *(Tuple **)((char *)func + 8); blk; blk = *(Tuple **)((char *)blk + 4)) {
        for (Tuple *t = *(Tuple **)((char *)blk + 4);
             t != *(Tuple **)((char *)blk + 0x20); t = Read_next(t)) {
            if (!(t->flags & 1) || t->opcode == 0x529)
                continue;
            Tuple *def = 0;
            for (Tuple *p = t->src; p; p = Read_next(p)) {
                unsigned char k = Read_kind(p);
                if (!((1u << k) & 0x66))
                    continue;
                if (k == 1) {
                    RenameNode *u = (RenameNode *)p->field_28;
                    if (u && Read_kind(u) == 1 && (RegAttrib[u->field_20 * 4] & 4))
                        continue;
                }
                if (k == 2) {
                    RenameNode *src = (RenameNode *)p->field_24;
                    if (Read_kind(src) == 4 && (src->flags & 2) && (src->field_a & 0x80)) {
                        p->field_14 = 0;
                        p->field_28 = 0;
                    } else if (!(Read_kind(src) == 3 || Read_kind(src) == 5 || Read_kind(src) == 6)) {
                        continue;
                    }
                }
                def = p;
            }
            if (!def)
                continue;
            RenameNode *sym = (RenameNode *)def->field_24;
            unsigned char k = Read_kind(sym);
            if (k == 1) {
                if (Read_next(sym) && Read_kind(Read_next(sym)) == 1 && (RegAttrib[Read_next(sym)->field_20 * 4] & 4))
                    continue;
            } else if (k == 2) {
                RenameNode *src = (RenameNode *)sym->field_c;
                if (src && ((Read_kind(src) == 3 || Read_kind(src) == 4) && (src->flags & 2) && (src->field_a & 0x80)))
                    Remove(def, t);
                else if (sym->field_4)
                    RemoveDst((Tuple *)sym->field_4, t);
            }
        }
    }
}

void __fastcall SsaGoptPushEntry(tagFUNC *func, SSACLASS cls);

// @ 0x101e5640 open other: the two walks over a tuple's sources and its dst, and the SsaGoptPopDef calls, are reconstructed, but the kind/opcode tables and the carry of the returned value differ
tagOPTRENAME *__fastcall SsaGoptPopTup(Tuple *t, tagBLOCK *block)
{
    tagOPTRENAME *saved = 0;
    if (t->opcode != 0x529) {
        if (t->field_14 & 3)
            SsaGoptPopDef(t, t, block);
        for (Tuple *p = t->src; p; p = p->next) {
            unsigned char k = p->kind;
            unsigned h = 1u << k;
            RenameNode *sym;
            if (!(h & 6))
                continue;
            sym = (RenameNode *)p->field_24;
            if (!sym->next)
                continue;
            if (k == 1) {
                RenameNode *u = (RenameNode *)p->field_28;
                if (u && u->kind == 1 && (RegAttrib[u->field_20 * 4] & 4))
                    continue;
                RenameNode *base = (RenameNode *)sym->field_c;
                if (NoCodeGenPass.v) {
                    if (base->field_10)
                        continue;
                    if (!(sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6))
                        continue;
                    if (!(sym->flags & 2) || !(sym->field_a & 0x80))
                        continue;
                } else if (sym->field_44 & 4) {
                    continue;
                }
            }
            if (p->field_14 & 3)
                saved = SsaGoptPopDef(p, p, block);
        }
    }
    for (Tuple *p = t->dst; p; p = p->next) {
        unsigned char k = p->kind;
        unsigned h = 1u << k;
        if (!(h & 6))
            continue;
        RenameNode *sym = (RenameNode *)p->field_24;
        if (!sym->next)
            continue;
        if (k == 1) {
            RenameNode *u = (RenameNode *)p->field_28;
            if (u && u->kind == 1 && (RegAttrib[u->field_20 * 4] & 4))
                continue;
            if (NoCodeGenPass.v) {
                RenameNode *base = (RenameNode *)sym->field_c;
                if (base->field_10 || !(sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6))
                    continue;
                if (!(sym->flags & 2) || !(sym->field_a & 0x80))
                    continue;
            }
        }
        if (t->opcode == 0x529 && k == 7 && (p->field_14 & 3))
            saved = SsaGoptPopDef(p, p, block);
    }
    return saved;
}

// @ 0x1005b4e0 open layout: the aliased-rename-candidate tests (QuerySideEffectHelper, the opcode sets and the cold RegAttrib case) are reconstructed, but the tail test and the hot/cold block order differ
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t)
{
    if (QuerySideEffectHelper(t, 1))
        return 0;
    unsigned char k = t->kind;
    if (k != 2 && k != 6)
        return 0;
    if (((RenameNode *)t->field_24)->field_c && ((RenameNode *)((RenameNode *)t->field_24)->field_c)->field_10)
        return 0;
    if (k == 6 && !tls_0.field_f5b4)
        return 0;
    Tuple *d = t->src;
    if (!d || t->dst)
        return 0;
    unsigned char dk = d->kind;
    unsigned h = 1u << dk;
    if (!(h & 0x66))
        return 0;
    if (dk == 1) {
        RenameNode *u = (RenameNode *)d->field_28;
        if (u && u->kind == 1 && (RegAttrib[u->field_20 * 4] & 4))
            return 0;
    }
    if (NoCodeGenPass.v) {
        if (dk != 2)
            return 0;
        RenameNode *sym = (RenameNode *)d->field_24;
        if (((RenameNode *)sym->field_c)->field_10)
            return 0;
        unsigned char sk = sym->kind;
        if (sk == 4 && (sym->flags & 2) && (sym->field_a & 0x80))
            return 0;
        return sk == 3 || sk == 5 || sk == 6;
    }
    if (dk != 1)
        return 0;
    RenameNode *sym = (RenameNode *)d->prev;
    if (!sym || (sym->field_14 & 3) != 2)
        return 0;
    Tuple *next = (Tuple *)sym->next;
    if (!next || next->opcode != 0x52c)
        return 0;
    Tuple *p2 = next->src;
    if (!p2 || !p2->next)
        return 0;
    if ((1u << p2->next->kind) & 0x180)
        return 0;
    unsigned char k2 = p2->kind;
    if (!((1u << k2) & 0x66))
        return 0;
    RenameNode *s2 = (RenameNode *)p2->field_24;
    if (!s2 || (s2->field_14 & 3) != 2)
        return 0;
    Tuple *final = (Tuple *)s2->next;
    return final && final->opcode == 0x52e;
}

// @ 0x1008f3e0 open other: the rho insertion and the two source walks around a copy are reconstructed, but the register for the temporary, the shifted stack arguments and the cold MakeSym path differ
void __fastcall SsaOptInsertRho(Tuple *a, Tuple *b, tagOPTRENAME *ren, tagBLOCK *block)
{
    (void)ren;
    void *bv = BvAllocPbv(0x18);
    *(unsigned char *)((char *)bv + 4) = 0x18;
    tagSYM *sym = SsaOptUnaliasedScalarSym(a);
    unsigned key = *(unsigned *)((char *)sym + 0x20);
    Tuple *src = a->src;
    Tuple *rho;
    if (a->kind == 2) {
        rho = (Tuple *)MakeSym(a, *(int *)((char *)sym + 0));
    } else {
        if (!src)
            return;
        MakeReg(a, *(int *)((char *)src + 0xc));
        rho = MakeRho(a, *(int *)((char *)src + 0x10));
    }
    Tuple::InsertBefore(src, rho);
    *(int *)((char *)rho + 0x2c) = (int)block;
    AppendDst(rho, a);
    if (b) {
        Tuple *cp = Copy((Tuple *)b->field_24, 0);
        *(int *)((char *)cp + 0x28) = 0;
        cp->field_14 &= ~3;
        set_ssa_DefNo(cp, 0);
        AppendSrc(rho, cp);
        tagSYM *s2 = SsaOptUnaliasedScalarSym(cp);
        SbvSetBit(bv, *(unsigned *)((char *)s2 + 0x20));
        for (Tuple *next = (Tuple *)b->src; next; next = (Tuple *)next->src) {
            tagSYM *s3 = SsaOptUnaliasedScalarSym((Tuple *)next->field_24);
            unsigned k3 = *(unsigned *)((char *)s3 + 0x20);
            if (!SbvTestBit(bv, k3)) {
                Tuple *cp2 = Copy((Tuple *)next->field_24, 0);
                *(int *)((char *)cp2 + 0x28) = 0;
                cp2->field_14 &= ~3;
                set_ssa_DefNo(cp2, 0);
                AppendSrc(rho, cp2);
            }
            SbvSetBit(bv, k3);
        }
    }
    if (SbvTestBit(bv, key))
        SsaOptPushDefRename(rho, 1, rho, 0, block);
}
