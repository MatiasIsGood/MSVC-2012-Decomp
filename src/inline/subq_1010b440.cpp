// The function inliner's main pass: build or refresh the flow graph, then walk the
// inline candidates and consider each one against the budget and the weights.
// build: /Oy
#include "tuple.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

struct tagBLOCK;
struct tagARC;
struct BlockHead { char pad_0[0x1c]; Tuple *firstTuple; Tuple *lastTuple; };
struct FlowGraph { BlockHead *firstBlock; BlockHead *lastBlock; };
struct tagFUNC {
    void *entry;
    int field_4;
    FlowGraph *flowGraph;
    char pad_c[0x48 - 0xc];
    int field_48;
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;
};
struct tagINL_WARNING;
struct ThreadState {
    char pad_0[0xdc4c];
    int field_dc4c;
    char pad_dc50[0xdcb8 - 0xdc50];
    int field_dcb8;
    unsigned line;
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int optimizing;
    char pad_dcf8[0xdd30 - 0xdcf8];
    int inlining;
    char pad_dd34[0xeba0 - 0xdd34];
    int field_eba0;
    int field_eba4;
    tagINL_WARNING *warningHead;
    tagINL_WARNING **warningTail;
    tagINL_WARNING *warningFree;
    int pogoEdited;
    int field_ebb8;
    char pad_ebbc[0x1073c - 0xebbc];
    int pogoPhase;
};
extern __declspec(thread) ThreadState tls_0;

struct tagCAND {
    tagCAND *next;
    Tuple *call;
    int depth;
    int wlo;
    int whi;
    char pad_14[8];
};
enum tagMEMPOOL { MP_6 = 6 };

void FgFreeExistingGraph(tagFUNC *);
void FgBuildBasicBlocks(tagFUNC *);
void FgAddAllArcs(tagFUNC *);
void PogoFgAnnotateFlowGraph(tagFUNC *);
void FgNumberBlocksHelper(FlowGraph *, void *, int);
void FgNumberArcs(tagFUNC *);
void FgFindDominatorsGraph(FlowGraph *);
void LgBuildLoopGraphMinimal(tagFUNC *, int);
void FgWeightGraph(tagFUNC *, int);
char *getmem(unsigned, unsigned);
void freemem(unsigned);
tagCAND *GetInlineCandidates(tagFUNC *, int *, int, int);
int ConsiderCandidate(tagCAND *, tagFUNC *, int, unsigned char, long *, unsigned char *, int, int, __int64);
unsigned __int64 __fastcall ApproxMulDiv(unsigned __int64, unsigned __int64, unsigned __int64);
void WarnForFailedInline(void *, Tuple *);
void InlFreeAllWarnings(void *, void *);
void InlCreateWarning(int, int, void *);
int SSGetIsExpanding(int);
void InlAddToLocalInlinedPureFunctionList(void *);
unsigned QueryCallSsrSideEffect();

// @ 0x1010b440 open 36% partial: outer structure only; the 2012 candidate walk, the weight scaling and the symbol-table bookkeeping are not reconstructed, profile block order and frame differ
long __fastcall DoInline(tagFUNC *f, int depth, long budget, int flags, unsigned __int64 weight)
{
    int hasFg = 0, recStarted = 0, count, inheld, start = budget;
    unsigned char life = 0;
    unsigned wasMarked;

    if (tls_0.optimizing != 0 && tls_0.pogoPhase != 1) {
        FgFreeExistingGraph(f);
        tls_0.field_dc4c = 1;
        FgBuildBasicBlocks(f);
        FgAddAllArcs(f);
        if (tls_0.pogoPhase == 2)
            PogoFgAnnotateFlowGraph(f);
        FgNumberBlocksHelper(f->flowGraph, f->entry, 1);
        FgNumberArcs(f);
        FgFindDominatorsGraph(f->flowGraph);
        LgBuildLoopGraphMinimal(f, 0);
        FgNumberBlocksHelper(f->flowGraph, f->entry, 1);
        FgNumberArcs(f);
        FgWeightGraph(f, 0);
        freemem(MP_6);
        hasFg = 1;
    }
    wasMarked = 0;
    inheld = (flags & 1) != 0;
    tagCAND *list = GetInlineCandidates(f, &count, inheld, hasFg);
    for (tagCAND *c = list; c; c = c->next) {
        void *callee = (void *)c->call->src;
        if (hasFg && (weight >> 32 != 0 || (unsigned)weight > 100000000)) {
            unsigned __int64 w = ((unsigned __int64)c->whi << 32) | (unsigned)c->wlo;
            unsigned __int64 r = ApproxMulDiv(w, weight, 100000000);
            c->wlo = (int)r;
            c->whi = (int)(r >> 32);
        }
        if (ConsiderCandidate(c, f, depth, (unsigned char)c->depth, &budget, &life, flags, count,
                              (__int64)c->wlo | ((__int64)c->whi << 32)) == 0) {
            InlFreeAllWarnings(0, 0);
            WarnForFailedInline(callee, c->call);
        } else {
            *(unsigned char *)((char *)callee + 0x8f) |= 2;
            if ((*(unsigned *)((char *)callee + 0x50) & 0x2080) == 0)
                InlCreateWarning(6, 0x2c7, 0);
        }
        count--;
    }
    if (!wasMarked)
        return start - budget;
    if (recStarted)
        ;
    return start - budget;
}
