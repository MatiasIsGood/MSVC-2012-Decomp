// SSA alias analysis: rename stack maintenance, use lists and hash tables.
// The compiler's per-thread SSA state lives at fixed offsets in the thread block.
#include "tuple.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" void __fastcall freemem(void *p);

struct tagBLOCK;
struct tagFUNC;
struct tagSYM;
struct tagKillAct;

extern __declspec(thread) void *tls_11460;
extern __declspec(thread) void *tls_11464;
extern __declspec(thread) void *tls_11468;
extern __declspec(thread) void *tls_11480;
extern __declspec(thread) void *tls_11484;
extern __declspec(thread) void *tls_11488;
extern __declspec(thread) void *tls_1148c;
extern __declspec(thread) void **tls_11490;
extern __declspec(thread) void **tls_11494;
extern __declspec(thread) int tls_11498;
extern __declspec(thread) int tls_1149c;
extern __declspec(thread) int tls_114a0;
extern __declspec(thread) int tls_114a4;
extern __declspec(thread) int tls_114a8;
extern __declspec(thread) int tls_114ac;
extern __declspec(thread) void **tls_114c0;
extern __declspec(thread) void **tls_114c4;
extern __declspec(thread) char *tls_114cc;
extern __declspec(thread) tagFUNC *tls_1145c;
extern __declspec(thread) int tls_114dc;
extern __declspec(thread) int tls_114e4;
extern __declspec(thread) int tls_114f8;
extern int g_103f3394;
extern int NoCodeGenPass;
extern "C" int __tls_index;

int SsaOptHshLeaf(Tuple *t);
int SsaDetermineIndirBucket(Tuple *t);
int SsaCmpTupleTrees(Tuple *a, Tuple *b);

void SsaIncreaseCurrentVarLimit();

struct ScalarList {
    int field_0;
    int field_4;
    int field_8;
    ScalarList *field_c;
    ScalarList *field_10;
};
int ItfPartialInterf(Tuple *a, Tuple *b);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *t);
void SsaOptKillWith(tagKillAct *obj);

void SsaKillCurrentUnaliasedScalars(Tuple *t);

struct tagOPTRENAME {
    int state;                                         // 0: killed
    int field_4;
    Tuple *field_8;
    int field_c;
    int field_10;
};

enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };
enum SSACLASS { SSACLASS_ONE = 1 };

void SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *ren, int flag);
void SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash);
tagOPTRENAME *SsaOptTos(int hash, Tuple *t);
void SsaResetRenameStacks(SSACLASS cls);
void SsaLoptRename(tagFUNC *func, int n, SSACLASS cls);
void SsaGoptPushEntry(tagFUNC *func, SSACLASS cls);
void SsaGoptOptimize(tagFUNC *func, SSACLASS cls);
Tuple *SsaDetermineRewrittenDef(Tuple *t, Tuple **out);
Tuple *SsaRewritePhiLval(Tuple *t, Tuple *a, Tuple *b);
Tuple *SsaRewriteNonPhiLval(Tuple *t, Tuple *a, Tuple *b);
int SsaOptIgnoreOperation(Tuple *t);
int SsaOptHshInstr(Tuple *t);
int BvAllocPbv(int kind);
int FbvTestBit(void *bv, unsigned bit);
int SbvTestBit(void *bv, unsigned bit);
void TupleType_Set(TupleType &t, unsigned v);

struct SsaSym { int field_0; int field_4; unsigned char kind; unsigned char field_9;
                unsigned char field_a; unsigned char field_b; void *field_c; int field_10;
                int field_14; int field_18; int field_1c; unsigned field_20; };
struct SsaFuncNode { SsaFuncNode *next; char pad[0x14]; int flags; };
struct tagFUNC { char pad[8]; SsaFuncNode *field_8; };

struct HshEntry { HshEntry *field_0; int field_4; Tuple *field_8; };
int SsaOptHshEa(Tuple *t);

// @ 0x1017b750 forced 0,1,2,3,4,5,6,8,11,10,7,9; counts entry=1000 fill; speed off
int SsaOptHshConst(Tuple *t)
{
    unsigned bucket = t->kind == 7 ? (unsigned)t->field_28 % 0xd3 : (unsigned)t->field_24 % 0xd3;
    for (HshEntry *e = ((HshEntry **)tls_11494)[bucket]; e; e = e->field_0) {
        Tuple *cand = e->field_8;
        if ((cand->kind == 7 || cand->kind == 8) && SsaCmpTupleTrees(t, cand))
            return e->field_4;
    }
    HshEntry *n = (HshEntry *)getmem(0x17, 0xc);
    ++tls_114a4;
    n->field_4 = tls_114a4;
    n->field_8 = t;
    n->field_0 = ((HshEntry **)tls_11494)[bucket];
    ((HshEntry **)tls_11494)[bucket] = n;
    return tls_114a4;
}

// @ 0x1019b490 open other: the use list is addressed through a 0xc-byte record in the thread block
struct SsaUseEntry { Tuple **def; Tuple *use; };
struct SsaUseList { int count; int cap; SsaUseEntry *items; };

void SsaAddUse(unsigned hash, Tuple **def, Tuple *use)
{
    SsaUseList *l = (SsaUseList *)(tls_114cc + hash * 0xc);
    if (l->count == l->cap) {
        if (l->count) {
            unsigned cap = l->count * 2;
            SsaUseEntry *p = (SsaUseEntry *)getmem(0x1a, cap * 8);
            memcpy(p, l->items, (unsigned)l->count * 8);
            l->items = p;
            l->cap = cap;
        } else {
            l->cap = 1;
        }
    }
    l->items[l->count].def = def;
    l->items[l->count].use = use;
    ++l->count;
}

// @ 0x101ae450 open schedule: the two reallocations keep the old byte count in a stack slot here
void SsaRealloc(int extra, int which)
{
    int old = tls_114a8;
    void *oldArray = tls_11488;
    int total = old + extra;
    tls_114a8 = total;
    tls_114ac += extra;
    void *p = getmem(0x17, total * 4);
    tls_11488 = p;
    unsigned bytes = old * 4;
    memcpy(p, oldArray, bytes);
    if (which) {
        void *old2 = tls_11484;
        void *p2 = getmem(0x18, (unsigned)tls_114a8 * 4);
        tls_11484 = p2;
        memcpy(p2, old2, bytes);
    }
}

void SsaGoptRename(tagFUNC *func, int n, SSACLASS cls);
