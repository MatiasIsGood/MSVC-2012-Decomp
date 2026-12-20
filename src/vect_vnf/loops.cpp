// Value-numbering / loop transformations of the vectoriser.
#include "vect.h"
#include "vnf.h"

// The compiler's thread state: the profile mode and the flaky-counts flag.
struct VnfThreadState {
    char pad_0[0x1073c];
    int profileMode;                 // 0x1073c: 2 when profile counts are in use
    char pad_10740[0x20];
    int flakyCounts;                 // 0x10760: the counts are not to be trusted
};
extern __declspec(thread) VnfThreadState tls_0;
#define tls_1073c tls_0.profileMode
#define tls_10760 tls_0.flakyCounts

// Is the loop triangular?
// @ 0x101ebb80 exact
bool __fastcall VNF_IsTriangularLoop(Tuple *t)
{
    VectInfo *info = (VectInfo *)t->field_3c;
    VectListNode *n;
    for (n = info->field_a8; n; n = n->next) {
        if (n->field_4)
            return true;
    }
    for (n = info->field_ac; n; n = n->next) {
        if (n->field_4)
            return true;
    }
    return false;
}

// @ 0x101ebbc0 exact
void __fastcall VNF_RemoveAllDoLoops(tagFUNC *func)
{
    VNF_RepairDoLoops(func);
    VNF_WalkLoopsHelper(func, (Tuple *)func->field_10, VNF_TransformToTuple);
    GoptRebuildFlowGraph(func, 0);
    VNF_SimpleDeadStores(func);
    SsaColor(func);
    GoptCleanUp(func);
}

// @ 0x101ebca0 forced frame align pad
void __fastcall VNF_RepairDoLoops(tagFUNC *func)
{
    VNF_ConstructDoLoopGraph(func, 0);
    VNF_WalkLoopsHelper(func, (Tuple *)func->field_10, sub_101ebd20);
    int saved = tls_10760;
    if (tls_1073c == 2)
        tls_10760 = 1;
    GoptRebuildFlowGraph(func, 0);
    if (tls_1073c == 2)
        tls_10760 = saved;
    VNF_InitStmtForm(func);
    VNF_WalkLoopsHelper(func, (Tuple *)func->field_10, sub_101ebc00);
    VNF_ConstructDoLoopGraph(func, 1);
}
