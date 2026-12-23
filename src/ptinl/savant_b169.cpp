// build: ltcg
// Functions of ptinl.obj: the shape of a partial inlinee, the redefinition walk of a tuple tree,
// and the remainder that partial inlining leaves in a function.
#include "tuple.h"

// Interprocedural summaries. bottomup.h has the same class, without the setter this file calls.
struct tagBV;
struct tagPARAMPTRGSINFO;
class BottomUpInformation {
    unsigned char field_0[0x10];
    tagBV *ipKilledRegsBv;
    tagBV *ipNotGlobalParamsBv;
    tagBV *ipReturnedParamsBv;
    tagBV *ipKillDerefParamsBv;
    tagBV *ipRefDerefParamsBv;
    tagPARAMPTRGSINFO *ipParamPtrGSInfo;
    unsigned ipSecureParamsBv;
    unsigned deadParamMap;
    unsigned char field_30[8];
    unsigned char ipParamPtrGSInfoCount;
    unsigned char : 4;
    unsigned char ipPtlInlineeNoReturn : 1;
    unsigned char : 3;
    unsigned char : 1;
    unsigned char ipRecursive : 1;
    unsigned char : 1;
    unsigned char ipIsNoReturn : 1;
    unsigned char : 2;
    unsigned char ipIsRestrict : 1;
public:
    bool get_ipIsNoReturn();
    void set_ipPtlInlineeNoReturn(bool on);
};

// A bit vector: the head of its word list and the pool it came from.
struct tagBV {
    void *head;                 // 0x00
    signed char pool;           // 0x04
};

struct tagBLOCKLIST {
    int key;                    // 0x00
    tagBLOCKLIST *next;         // 0x04
    int field_8;                // 0x08
};

struct tagBLOCK;

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

// The bottom-up inlining data a symbol's inlineData points to.
struct InlineData {
    char field_0[0x40];
    tagBV *field_40;            // 0x40
    char field_44[0xc];
    BottomUpInformation bui;    // 0x50
    char field_8c[0x26];
    unsigned char field_b2;     // 0xb2
};

// A symbol of the compiler's own tables. Only the fields these functions read.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;          // 0x20
    char field_24[0x10];
    unsigned char field_34;     // 0x34
    char field_35;
    char field_36[5];
    unsigned field_3b;          // 0x3b (unaligned)
    char field_3f[0x19];
    InlineData *inlineData;     // 0x58
    unsigned field_5c;          // 0x5c
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xd8];
    unsigned field_e4;          // 0xe4
    unsigned field_e8;          // 0xe8
};

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// What the compiler keeps per thread, from the variable's start (thread offset 8).
struct InlineState {
    char field_0[0xdcf8];
    int field_dcf8;             // 0xdcf8
    char field_dcfc[0x10734 - 0xdcfc];
    int field_10734;            // 0x10734
};
extern __declspec(thread) InlineState tls_8;

// The thread's state as a pointer known not to be null: that keeps `add eax, 8` before the field
// (docs/codegen.md, Thread-local state).
static __forceinline InlineState *ThreadState()
{
    InlineState *state = &tls_8;
    __assume(state != 0);
    return state;
}

enum tagMEMPOOL { POOL_5 = 5 };

int __fastcall PtInlRemoveExitGotos(tagFUNC *func);
void FgBuildBasicBlocks(tagFUNC *func);
void FgAddAllArcs(tagFUNC *func);
// LTCG stand-in for the graph builder, whose bool argument is unused.
__declspec(noinline) void FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
}
void __fastcall FgRemoveDuplicateArcs(tagFUNC *func);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
int __fastcall PtInlFindInitialPartialInlinee(tagFUNC *func, int *shape);
tagBLOCKLIST *__fastcall PtInlEnumRmdrEntries(tagFUNC *func);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
bool __fastcall SSSetEEAlwaysPartialInline(tagSYMBOL *sym, bool value);
void __fastcall PtInlMarkInlinedCallees(tagFUNC *func);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlCollectBUInfo(tagFUNC *func, tagBLOCKLIST *entries, int shape);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeExistingGraph(tagFUNC *func);
void __fastcall PtInlReplaceExitGotos(tagFUNC *func);

// @ 0x1017f9b0 open 93% layout: the profile's block order (the success path after the shared return) and shrink-wrapped saves; SSGetEEAlwaysPartialInline keeps the symbol in ecx in the original (LTCG), and the thread state is at this link's TLS offset, not 8
void __fastcall PtInlGetPartialInlineeShape(tagFUNC *func)
{
    int shape;
    if (CGnodes.value && !ThreadState()->field_dcf8 && !PogoMasterFlag.value) {
        int removed = PtInlRemoveExitGotos(func);
        FgBuildFlowGraphMinimal(func, false);
        FgRemoveDuplicateArcs(func);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        FgFindDominatorsGraph(func->graph);
        LgFindReachableGraph(func->graph);
        tagBV *bv = BvAllocPbv(POOL_5);
        bv->pool = 5;
        func->symbol->inlineData->field_40 = bv;
        if (PtInlFindInitialPartialInlinee(func, &shape)) {
            tagBLOCKLIST *entries = PtInlEnumRmdrEntries(func);
            if (entries) {
                if (SSGetEEAlwaysPartialInline(func->symbol)) {
                    if (func->symbol->inlineData->field_b2 & 2)
                        PtInlMarkInlinedCallees(func);
                } else {
                    SbvFreeList(func->symbol->inlineData->field_40);
                }
                PtInlEncodeDecodeShape(func, 0, 0);
                PtInlCollectBUInfo(func, entries, shape);
            } else {
                SSSetEEAlwaysPartialInline(func->symbol, false);
            }
        } else {
            SSSetEEAlwaysPartialInline(func->symbol, false);
        }
        LgFreeReachInfoGraph(func->graph);
        FgFreeDomInfoGraph(func->graph);
        FgFreeExistingGraph(func);
        if (removed)
            PtInlReplaceExitGotos(func);
    } else {
        SSSetEEAlwaysPartialInline(func->symbol, false);
        tagBV *bv = BvAllocPbv(POOL_5);
        bv->pool = 5;
        func->symbol->inlineData->field_40 = bv;
    }
}

// A symbol of the backend: the fields the redefinition walk reads.
#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[3];
    tagSYM *equiv;              // 0x0c
    tagSYM *nextEquiv;          // 0x10
    int field_14;               // 0x14
    Tuple *definition;          // 0x18
    int field_1c;               // 0x1c
    unsigned long key;          // 0x20
    long size;                  // 0x24
    long offset;                // 0x28
};
#pragma pack(pop)

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return other == sym || (other->offset < sym->offset + sym->size &&
                            sym->offset < other->offset + other->size);
}

static __forceinline int IsRegKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1017dd90 open 94% layout: the profiled switch compares the operand kind 2 first; this build compares 1 first, and the entry block sits last
int __fastcall PtInlRedefdTree(Tuple *expr, tagBV *defs)
{
    if (expr->kind == 0xe || expr->kind == 0x12)
        return 1;
    for (Tuple *t = expr->src; t; t = t->next) {
        if (IsRegKind(t->kind)) {
            tagSYM *sym = t->sym;
            if (sym->definition) {
                if (PtInlRedefdTree(sym->definition, defs))
                    return 1;
                continue;
            }
        }
        switch (t->kind) {
        case 2: {
            tagSYM *sym = t->sym;
            if (sym->kind == 5 || sym->kind == 3 || sym->kind == 4 || sym->kind == 6
                || SbvTestBit(defs, ~1UL)) {
                for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
                    if (Overlap(sym, p) && SbvTestBit(defs, p->key))
                        return 1;
            }
            break;
        }
        case 1: {
            tagSYM *reg = t->reg;
            if (reg && reg->kind == 1)
                return 1;
            break;
        }
        case 5:
        case 6: {
            if (SbvTestBit(defs, ~1UL))
                return 1;
            tagSBVNEXTPOS pos;
            for (unsigned long key = SbvNextEx((tagBV *)expr->field_2c, &pos); key != ~0UL;
                 key = SbvNextEx(0, &pos)) {
                tagSYM *sym = SymKeyToSym(key);
                for (tagSYM *p = sym; p; p = p->nextEquiv)
                    if (SbvTestBit(defs, p->key))
                        return 1;
            }
            break;
        }
        }
    }
    return 0;
}

// A block of the flow graph: only what this file reads.
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    char field_8[0x10];
    unsigned flags;             // 0x18
    char field_1c[0x8c];
    tagBV *field_a8;            // 0xa8
    char field_ac[0xc];
    unsigned long field_b8;     // 0xb8
};

struct tagGRAPH;

void __fastcall InlCollectInfo(tagFUNC *func);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
void __fastcall GrInitUnvisited2(tagGRAPH *graph);
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlDoInlineeClosure(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlDoRemainderClosure(tagFUNC *func, tagBLOCKLIST *entries);
void __fastcall PtInlFinishRemainder(tagFUNC *func, tagBLOCKLIST *entries, unsigned long shape);
int __fastcall MscCheckNoReturnBlock(tagBLOCK *block);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

// @ 0x1017cf70 open 91% layout: the profile's block order, with the cold piece behind the return; the thread state is at this link's TLS offset, not 8
tagFUNC *__fastcall PtInlGetRemainder(tagFUNC *func)
{
    tagBLOCKLIST *entries = 0;
    unsigned long shape = 0;
    FgBuildFlowGraphMinimal(func, false);
    InlCollectInfo(func);
    if (func->symbol->inlineData->field_40->head == 0 && ThreadState()->field_10734 == 0)
        return func;
    int removed = PtInlRemoveExitGotos(func);
    if (removed)
        FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    LgFindReachableGraph(func->graph);
    GrInitUnvisited((tagGRAPH *)func->graph);
    GrInitUnvisited2((tagGRAPH *)func->graph);
    if (ThreadState()->field_10734 == 2) {
        PogoInlineDecodeAllEntries(func, &entries, &shape);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            if (FbvTestBit(block->field_a8, func->graph->first->field_b8))
                block->flags |= 1;
    } else {
        PtInlEncodeDecodeShape(func, &entries, &shape);
    }
    PtInlDoInlineeClosure(func, func->graph->first);
    PtInlDoRemainderClosure(func, entries);
    PtInlFinishRemainder(func, entries, shape);
    LgFreeReachInfoGraph(func->graph);
    if (removed)
        PtInlReplaceExitGotos(func);
    InlineData *data = func->symbol->inlineData;
    if ((func->field_e4 & 0x80000)
        || (!(func->symbol->field_20 & 0x80)
            && !(func->symbol->field_34 == 4 && (func->symbol->field_3b & 0x8000)
                 && data->bui.get_ipIsNoReturn()))) {
        if (removed)
            FgBuildFlowGraphMinimal(func, false);
        if (MscCheckNoReturnBlock(func->graph->last))
            func->symbol->inlineData->bui.set_ipPtlInlineeNoReturn(true);
    }
    FgFreeExistingGraph(func);
    return func;
}

// The original setter ignores its argument; with the body visible the link drops it, as it did there.
__declspec(noinline) void BottomUpInformation::set_ipPtlInlineeNoReturn(bool on)
{
    if (ipParamPtrGSInfoCount)
        ipPtlInlineeNoReturn = true;
}
