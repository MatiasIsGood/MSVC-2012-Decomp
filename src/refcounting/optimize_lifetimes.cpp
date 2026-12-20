#include "flowblocks.h"
struct ThreadState {
    char field_0[0x108e9];
    unsigned char field_108e9;
};
extern __declspec(thread) ThreadState tls_8;
class RefCounting {
public:
    bool BuildRefPtrLifetimes(tagFUNC *);
    static void InlineRefInstrs(tagFUNC *, bool);
};
class RefCountingOpt : public RefCounting {
    bool NumberInstrsPerBlock(tagFUNC *);
    void MergeLifetimes(tagFUNC *);
    void RemoveRedundent(tagFUNC *);
public:
    static bool IsEnabled();
    void OptimizeLifetimes(tagFUNC *);
};
int GoptFuncIsHuge();
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators(tagFUNC *);
void SsaSetContainingBlocks(tagFUNC *);
void SsaOptimizeEnd(tagFUNC *);
void SsaClearContainingBlocks(tagFUNC *);

// @ 0x1004e850 open 91% other: NumberInstrsPerBlock gets this and MergeLifetimes gets func; the original omits this and pushes a dummy slot.
void RefCountingOpt::OptimizeLifetimes(tagFUNC *func)
{
    if (!IsEnabled())
        return;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->field_108e9)
        return;
    if (GoptFuncIsHuge()) {
        InlineRefInstrs(func, true);
        return;
    }
    if (BuildRefPtrLifetimes(func)) {
        LgFindReachableGraph(func->graph);
        FgFindPostDominators(func);
        SsaSetContainingBlocks(func);
        if (NumberInstrsPerBlock(func)) {
            MergeLifetimes(func);
            RemoveRedundent(func);
        }
        SsaOptimizeEnd(func);
        SsaClearContainingBlocks(func);
    }
    InlineRefInstrs(func, true);
}
