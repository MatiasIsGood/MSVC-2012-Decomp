// SSA alias analysis: instruction initialization, forward vectors, killing, popping and rewriting.
// Tuple layout read off c2.dll 17.00.61030.
#include "accessors.h"

CHECKED_READ(next)
CHECKED_READ(kind)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *succ;                    // 0x34
};

extern int NoCodeGenPass;
extern const unsigned long RegAttrib[];

extern "C" void __fastcall freemem(int);
extern "C" void *__fastcall GetPool();
extern "C" void *__fastcall p2malloc(unsigned);
extern "C" void *__fastcall getmem(int, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

extern __declspec(thread) int tls_11464[];
extern __declspec(thread) int tls_11468[];
extern __declspec(thread) int tls_11474;
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) int tls_114ac;
extern __declspec(thread) int tls_114b0;
extern __declspec(thread) int tls_114b4;
extern __declspec(thread) int tls_114d4;
extern __declspec(thread) int tls_114d8;
extern __declspec(thread) int tls_114e4;
extern __declspec(thread) int tls_114f8;
extern __declspec(thread) int tls_11478;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) int tls_114c0;
extern __declspec(thread) int tls_114cc[];
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_114e4;
extern __declspec(thread) int tls_1146c;
extern __declspec(thread) int tls_11470;
extern __declspec(thread) int tls_11488[];
extern __declspec(thread) int tls_1073c;

struct tagBLOCK {
    tagBLOCK *next;              // +0
    char pad[0x18];              // +4
    Tuple *first;                // +0x1c
    Tuple *last;                 // +0x20
};

struct tagFUNC { void *field_0; tagBLOCK **blocks; };

struct tagOPTRENAME {
    int state;                   // +0
    int field_4;                 // +4
    Tuple *field_8;              // +8
    int field_c;                 // +0xc
    int field_10;                // +0x10
};

struct tagSYM {
    int field_0, field_4;
    unsigned char kind;          // +8
    unsigned char pad[3];
    void *field_c;               // +0xc
    int field_10, field_14, field_18, field_1c;
    int field_20, field_24, field_28;
};

enum SSACLASS { SSA_ALIASED = 1, SSA_UNALIASED = 2, SSA_OTHER = 3 };

struct BitVector { unsigned words[1]; };
unsigned SbvNextEx(BitVector *, BitVector *);
int SymKeyToSym(int);
void __fastcall SsaOptInsertRho(Tuple *, Tuple *, Tuple *);
void __fastcall ItfGetPas(void *);
void __fastcall SsaOptKillWithCall(Tuple *, ...);
void __fastcall SsaKillCurrentUnaliasedScalars(Tuple *);
void __fastcall SsaOptKillWithRegSet(Tuple *, Tuple *, tagBLOCK *);
void __fastcall SsaOptPushDefRename(Tuple *, int, Tuple *, int, tagBLOCK *);
tagOPTRENAME *__fastcall SsaOptTos(int, Tuple *);
int __fastcall SsaOptHshLeaf(Tuple *);
tagSYM *__fastcall SsaOptUnaliasedScalarSym(Tuple *);
int __fastcall SsaGoptPopDef(Tuple *, tagBLOCK *);
Tuple *__fastcall SsaGoptPopTup(Tuple *);
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *, tagBLOCK *);
void __fastcall SsaLoptRenameRval(Tuple *, tagBLOCK *, int);
void __fastcall SsaColor(tagFUNC *);
void __fastcall SsaOptCleanup(tagFUNC *);
void __fastcall SsaComputeForwardEdges(tagFUNC *);
void __fastcall FgNumberBlocksHelper(tagBLOCK *, void *, int);
void __fastcall FgFindDominatorsGraph(tagBLOCK *);
void __fastcall GrInitUnvisited(tagBLOCK *);
void __fastcall SsaOptInitialize(tagFUNC *, int *, int *, int);
void __fastcall SsaConstructIDF(tagFUNC *, int);
void __fastcall SsaOptRenameInit(tagFUNC *);
void __fastcall SsaGoptRename(tagFUNC *, int *, int);
void __fastcall SsaPostPass(tagFUNC *, int);
void __fastcall SsaAliasedRewrite(tagFUNC *);
void __fastcall SsaOptimizeAliasedEnd(tagFUNC *);
void __fastcall SsaOptRangeCheck(tagFUNC *);
void __fastcall SsaOptIncludeAllUnaliasedUses(tagFUNC *);
void __fastcall SsaPartiallyAvailable(tagFUNC *);
void __fastcall SsaComputeDomTree(tagFUNC *, int);
void __fastcall set_ssa_DefNo(Tuple *, int);
Tuple *__fastcall MakeUnary(int, Tuple *, void *, int, void *);
int __fastcall SsaValidateCmovBlock(void *, Tuple *);
void __fastcall UnlinkSrc(Tuple *, Tuple *);
void *__fastcall InsertAfter(int, Tuple *, void *);
void __fastcall SsaOptPushDef(Tuple *, int, void *, int);
void __fastcall Unlink(Tuple *);
void __fastcall SduMoveTreeBefore(Tuple *, Tuple *);
Tuple *__fastcall Copy(Tuple *);
void __fastcall InsertBefore(Tuple *, Tuple *);
void __fastcall PrependSrc(Tuple *, Tuple *);
Tuple *__fastcall FindBlock(Tuple *);

static inline unsigned char byte_at(const void *p, int off) { return *(const unsigned char *)((const char *)p + off); }
static inline int int_at(const void *p, int off) { return *(const int *)((const char *)p + off); }
static inline void set_byte(void *p, int off, unsigned char v) { *(unsigned char *)((char *)p + off) = v; }
static inline void set_int(void *p, int off, int v) { *(int *)((char *)p + off) = v; }

// ---- 0x10084a70 ----
void __fastcall SsaOptInitializeInstr(Tuple *t, int n);

// ---- 0x10169170 ----
void __fastcall SsaAllocateForwardVects();

// ---- 0x1008eeb0 ----
void __fastcall SsaLoptTerminatePartials(tagBLOCK *block);

// ---- 0x101697e0 ----
tagOPTRENAME *__fastcall SsaGoptPopAliased(Tuple *t, tagBLOCK *block);

// ---- 0x10065d10 ----
// @ 0x10065d10 open other: SSA cleanup walk not yet matched
void __fastcall SsaOptimizeEnd(tagFUNC *func)
{
    SsaColor(func);
    tls_114e4 = 0;
    tagBLOCK *first = *func->blocks;
    if (first) {
        set_int(first, 0xc8, 0);
        set_int(first, 0x84, 0);
        set_int(first, 0x88, 0);
        set_int(first, 0x8c, 0);
        set_int(first, 0x90, 0);
    }
    if (tls_1146c || tls_11470) {
        tls_1146c = 0;
        tls_11470 = 0;
        for (tagBLOCK *b = *func->blocks; b; b = b->next) {
            for (Tuple *t = b->first; t != b->last; t = t->next) {
                if (t->kind == 0x17 || (t->flags & 1)) {
                    if (t->field_24 && byte_at((void *)t->field_24, 0xc) != 0x17) {
                        void *lv = (void *)int_at((void *)t->field_24, 0x2c);
                        while (lv) {
                            set_int(lv, 0x18, 0);
                            lv = (void *)int_at(lv, 4);
                        }
                    }
                }
            }
        }
    }
    BitVector bv;
    int idx = SbvNextEx(&bv, &bv);
    while (idx != -1) {
        void *sym = (void *)SymKeyToSym(idx);
        if (sym && int_at(sym, 0xc))
            set_byte(sym, 9, byte_at(sym, 9) & ~2);
        idx = SbvNextEx(0, &bv);
    }
    idx = SbvNextEx(&bv, &bv);
    while (idx != -1) {
        void *sym = (void *)SymKeyToSym(idx);
        if (sym && int_at(sym, 0xc))
            set_byte(sym, 0xa, byte_at(sym, 0xa) & 0x7f);
        idx = SbvNextEx(0, &bv);
    }
}

// ---- 0x10065b40 ----
// @ 0x10065b40 open other: top-level SSA driver not yet matched
void __fastcall SsaOptimize(tagFUNC *func, int a, int b, int c, int d, int e, int f)
{
    (void)d; (void)f;
    tls_114e4 = 0;
    tls_114b8 = c;
    tagBLOCK *blocks = (tagBLOCK *)func->blocks;
    FgNumberBlocksHelper(blocks, func->field_0, 1);
    FgFindDominatorsGraph(blocks);
    freemem(0x16); freemem(0x17); freemem(0x18); freemem(0x19); freemem(0x1a);
    int v1 = 0, v2 = 0;
    SsaOptInitialize(func, &v1, &v2, a);
    SsaConstructIDF(func, v1);
    SsaOptRenameInit(func);
    SsaGoptRename(func, &v2, 3);
    if (a) {
        GrInitUnvisited(blocks);
        SsaGoptRename(func, &v1, 1);
    }
    if (e) {
        SsaOptRangeCheck(func);
        return;
    }
    if (b) {
        SsaPostPass(func, a);
        SsaAliasedRewrite(func);
        if (!f)
            SsaOptimizeAliasedEnd(func);
        else
            SsaPartiallyAvailable(func);
    } else {
        SsaOptIncludeAllUnaliasedUses(func);
    }
    SsaOptCleanup(func);
    SsaComputeForwardEdges(func);
}

// ---- 0x10168f90 ----
// @ 0x10168f90 open other: forward-vector filling not yet matched
void __fastcall SsaFillForwardVects(tagFUNC *func)
{
    tagBLOCK *first = *func->blocks;
    tagBLOCK *blk = first->next;
    while ((void *)blk != (void *)first->last) {
        if (byte_at(blk, 0xd) & 1) {
            unsigned char kind = byte_at(blk, 0xc);
            int op = int_at(blk, 8);
            if (kind != 0x15 && op != 0x577 && op != 0x547 && op != 0x54e &&
                op != 0x54d && op != 0x54c && kind != 0x14 && op != 0x555 &&
                byte_at(blk, 0x25) != 0x12) {
                for (Tuple *leaf = (Tuple *)int_at(blk, 0x30); leaf; leaf = leaf->next) {
                    unsigned char lk = leaf->kind;
                    if (((1u << lk) & 6) == 0 && ((1u << lk) & 0x60) == 0 && lk != 7)
                        continue;
                    if (lk == 1) {
                        void *o = (void *)leaf->field_28;
                        if (o && byte_at(o, 8) == 1 && (RegAttrib[int_at(o, 0x20)] & 4))
                            break;
                    }
                    unsigned def = (unsigned)leaf->field_14 >> 2;
                    int *vecs = tls_114cc + 0x114cc / 4;
                    int slot = (int)(def * 3);
                    int idx = vecs[slot];
                    if (idx == vecs[slot + 1]) {
                        int newidx = idx + idx;
                        char *buf = (char *)getmem(0x1a, (unsigned)newidx * 8);
                        memcpy(buf, (void *)(__int64)int_at(&vecs[slot], 8), (unsigned)idx * 8);
                        set_int(&vecs[slot], 8, (int)buf);
                        vecs[slot + 1] = newidx;
                    }
                    set_int(&vecs[slot], 8 + idx * 8, (int)blk);
                    ++vecs[slot];
                }
            }
        }
        blk = blk->next;
    }
}

// ---- 0x100dc910 ----
void __fastcall SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);

// ---- 0x1005ce30 ----
void __fastcall SsaLoptRenameInstrUnaliased(Tuple *t, tagBLOCK *block, int flag);

// ---- 0x1005e060 ----
tagOPTRENAME *__fastcall SsaOptMaintainAssociateSet(Tuple *t, Tuple *a, int b, tagOPTRENAME *arg1, tagOPTRENAME *arg2, tagBLOCK *block);

// ---- 0x101ad000 ----
// @ 0x101ad000 open 61% other: forward rewrite/store not yet matched
int __fastcall SsaRewriteAndStoreForward(Tuple *t, Tuple *b, Tuple *c, int d, Tuple **out)
{
    (void)c; (void)d; (void)out;
    if (!(b->flags & 1))
        return 0;
    Tuple *blk = FindBlock(b);
    int done = 0;
    if (int_at(blk, 4) || int_at((void *)int_at(blk, 0xc), 0))
        done = 1;
    if (!done && (t->opcode != 0x510 || Read_kind(b) != 6 || Read_next(b)))
        done = 1;
    if (!done) {
        Tuple *src = t->src;
        if (Read_kind(src) == 6 || Read_next(src)) {
            Tuple *lhs = Read_next(src);
            if (!(byte_at(lhs, 0x1c) & 0x80) || Read_next(lhs))
                done = 1;
        }
    }
    if (!done) {
        Tuple *instr = (Tuple *)int_at((void *)int_at(blk, 8), 0x20);
        instr = instr->prev;
        if (Read_kind(instr) == 0x11 && instr->field_2c) {
            if (tls_1073c == 2 || b->succ)
                done = 1;
            else if (!SsaValidateCmovBlock(blk, t))
                done = 1;
            else {
                Tuple *s = t->src;
                UnlinkSrc(t, s);
                Tuple *nv = MakeUnary(0x510, (Tuple *)int_at(b, 0x10), (void *)1, 0, 0);
                SsaOptPushDef(nv, 2, b, 0);
                Unlink(t);
            }
        }
    }
    if (!done) {
        int def = b->field_14 >> 2;
        int *tbl = tls_11488;
        int d = tbl[def];
        Tuple *n = (Tuple *)int_at((void *)int_at((void *)d, 0x1c), 4);
        int end = int_at((void *)int_at((void *)d, 0x1c), 0x20);
        int found = 0;
        while ((int)n != end) {
            if ((n->flags & 1) && Read_kind(n) != 0x1a && n->opcode == 0x529) {
                Tuple *sub = n->succ;
                if (Read_kind(sub) == 7 && int_at(sub, 0x28) == d && int_at(sub, 0x2c) == end) {
                    found = 1;
                    break;
                }
            }
            n = Read_next(n);
        }
        if (found) {
            set_ssa_DefNo(b, 0);
            b->field_14 &= ~3;
            Tuple *cp = Copy(n);
            set_ssa_DefNo(cp, 0);
            cp->field_14 &= ~3;
            cp->prev = (Tuple *)end;
            InsertBefore(cp, b);
            PrependSrc(cp, t);
            Tuple *src2 = b->src;
            if (((1u << Read_kind(src2)) & 6) && src2->field_24 &&
                int_at((void *)src2->field_24, 0x18))
                SduMoveTreeBefore((Tuple *)int_at((void *)src2->field_24, 0x18), t);
        }
    }
    return 1;
}

// ---- 0x10084820 ----
void __fastcall SsaOptInitialize(tagFUNC *func, int *out1, int *out2, int flag);

// ---- 0x10169490 ----
void __fastcall SsaOptPop(tagBLOCK *block, SSACLASS cls);
