// The global-register pass: set up the thread's state and run the sub-passes in order.
#include <stddef.h>
struct tagBV {
    void *head;                                 // 0x00
    signed char pool;                           // 0x04
};

struct tagBLOCK {
    tagBLOCK *next;                             // 0x00
    char pad_4[0x54];
    tagBV *field_58;                            // 0x58
};

struct tagFG {
    tagBLOCK *blocks;                           // 0x00
    tagBLOCK *entryBlock;                       // 0x04
};

struct tagLOOP;
struct tagFUNC {
    char pad_0[8];
    tagFG *fg;                                  // 0x08
    tagLOOP *loops;                             // 0x0c
    char pad_10[0xd4];
    unsigned flags;                             // 0xe4
};

struct tagSYM;
enum tagMEMPOOL { MEMPOOL_8 = 8, MEMPOOL_9 = 9 };
enum FPMOperation { FPM_OP_10 = 10 };

class ValidateNoWorkerWrite {};
template <typename T, typename Validator> class AccessControlled {
public:
    T value;
};

// The compiler's per-thread state begins 8 bytes into the thread block.
struct GrgThreadState {
    char pad_8[0xca20 - 8];
    char table_ca20[0x1000];                    // 0xca20
    char pad_da20[0xdf00 - 0xda20];
    tagBV *bitvectors[8];                       // 0xdf00 .. 0xdf1c (offset 0xdef8 in tls_8)
    int field_df20;                             // 0xdf20
    int field_df24;                             // 0xdf24
    tagBV *field_df28;                          // 0xdf28
    tagBV *field_df2c;                          // 0xdf2c
    unsigned char field_df30;                   // 0xdf30
    char pad_df31[0xdf98 - 0xdf31];
    int field_df98;                             // 0xdf98
    void *field_df9c;                           // 0xdf9c
    char table_dfa0[0x100];                     // 0xdfa0
    int field_e0a0;                             // 0xe0a0
    char pad_e0a4[0xec38 - 0xe0a4];
    int field_ec38;                             // 0xec38
};
extern __declspec(thread) GrgThreadState tls_8;

extern "C" void *__cdecl memset(void *, int, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(tagMEMPOOL pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall CmdIdentifyImmedCandidates(tagFUNC *func);
int __fastcall EnumerateSymbols(unsigned long immedCount);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
void __fastcall GrgCollectEnterKilledLocal(tagFUNC *func);
void __fastcall ReachingOccurGenKill(tagFUNC *func, int count);
void __fastcall GrgAvoidFpEnterloads(tagFUNC *func);
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, tagLOOP *loops);
void __fastcall GrgPropagateSetsBackwards(tagFUNC *func);
void __fastcall GrgPropagateSetsForwards(tagFUNC *func, int forward);
void __fastcall GrgComputeMinimalSets(tagFUNC *func);
void __fastcall AvoidAirlocks(tagFUNC *func);
void __fastcall Enterloads(tagFUNC *func);
void __fastcall InitLoopRefdSyms(tagLOOP *loops, unsigned long count);
int __fastcall ComputeLifetimes(tagBLOCK *entryBlock, int count);
void __fastcall PropagateRefsUp(tagLOOP *loops);
void __fastcall CreateGlobregs(tagSYM **result);
void __fastcall RewriteAsGlobregs(tagFUNC *func, tagSYM **globregs);
void __fastcall NColHandleWorthlessCandidates(tagFUNC *func);
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *func);
void __fastcall MscVolatileCleanup(tagFUNC *func);
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

static __forceinline tagBV *AllocBvPool9()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}

// @ 0x1016a6e0 forced 0,1,2,3,4,21,6,8,9,10,22,11,12,13,15,16,17,18,19,20/5,7,14; counts entry=1000 fill bi@101.0=0:0:0; speed off
void __fastcall Globregs(tagFUNC *func)
{
    freemem(MEMPOOL_8);
    freemem(MEMPOOL_9);
    char *state = (char *)&tls_8;
    for (int off = (int)offsetof(GrgThreadState, bitvectors);
         off < (int)(offsetof(GrgThreadState, bitvectors) + sizeof(tls_8.bitvectors));
         off += sizeof(tagBV *))
        *(tagBV **)(state + off) = AllocBvPool9();

    tls_8.field_df98 = 1;
    tls_8.field_df20 = 0;
    if (!tls_8.field_e0a0)
        tls_8.field_e0a0 = 1;
    memset(tls_8.table_ca20, 0, 0x1000);
    memset(tls_8.table_dfa0, 0, 0x100);

    unsigned long candidates = CmdIdentifyImmedCandidates(func);
    tls_8.field_df28 = AllocBvPool9();
    unsigned char fp = FPMOperationIsAllowed(FPM_OP_10);
    if (fp) {
        tls_8.field_df2c = AllocBvPool9();
        tls_8.field_df30 = 1;
    } else {
        tls_8.field_df30 = fp;
    }

    int symbols = EnumerateSymbols(candidates);
    GrgCollectEnterKilledLocal(func);
    tls_8.field_df9c = getmem(MEMPOOL_8, symbols * 4);
    ReachingOccurGenKill(func, symbols);
    if (tls_8.field_df30)
        GrgAvoidFpEnterloads(func);
    if (tls_8.field_df28->head)
        GrgAvoidLousyLoadsInLoops(func, func->loops);
    GrgPropagateSetsBackwards(func);
    GrgPropagateSetsForwards(func, 1);
    GrgComputeMinimalSets(func);
    if (!(func->flags & 0x4800000))
        AvoidAirlocks(func);

    for (tagBLOCK *block = func->fg->blocks; block; block = block->next) {
        if (block->field_58) {
            SbvFree(block->field_58);
            block->field_58 = 0;
        }
    }

    Enterloads(func);
    tls_8.field_df24 = 0;
    InitLoopRefdSyms(func->loops, symbols);
    int lifetimes = ComputeLifetimes(func->fg->entryBlock, candidates);
    PropagateRefsUp(func->loops);
    GrgPropagateSetsBackwards(func);
    tagSYM **globregs = (tagSYM **)getmem(MEMPOOL_8, lifetimes * 4);
    CreateGlobregs(globregs);
    RewriteAsGlobregs(func, globregs);
    if (UseNewColor.value)
        NColHandleWorthlessCandidates(func);
    GrgAvoidFpConstantLoads(func);
    if (tls_8.field_ec38)
        MscVolatileCleanup(func);
}
