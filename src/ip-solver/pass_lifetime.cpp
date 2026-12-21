// build: /EHs-c-
#include "callgraph_pass.h"
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xaf];
    unsigned char flags;
};

namespace InterProceduralSolver {
inline CallGraphPass::WorkList::WorkList(unsigned n) : bits(FbvCreate(SolverPool, n)), size(n) {}

// @ 0x101b22e0 exact
CallGraphPass::CallGraphPass(CallGraph *cg)
    : bottomUp(cg->count + 1), topDown(cg->count + 1)
{
    graph = cg;
}

// @ 0x101378f0 open 86% frame: iterator comparison duplicated at loop entry and the list address spills at -16 instead of -12
bool CallGraphPass::UnRegisterCallGraphSolver(CallGraphSolver *solver)
{
    Solvers::Link *head = solvers.head;
    Solvers::Iterator end = { head };
    Solvers::Link *link = head->next;
    Solvers::Iterator it = { link };
    while (it != end && link->value != solver) {
        link = link->next;
        it.position = link;
    }
    Solvers::Iterator sentinel = { head };
    if (it != sentinel) {
        solvers.erase(it);
        solver->pass = 0;
        return true;
    }
    return false;
}

// @ 0x10137ff0 forced 0,1,2,6,7,8,3,4,5,9,10; counts entry=1000 bi@17.0=0:0:0 fill; speed off; reg node edi; reg link esi
void CallGraphPass::Finalize()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (graph->IsValidNode(node) && !(node->flags & 8)) {
            Solvers::Link *link = solvers.head;
            while ((link = link->next) != solvers.head) {
                CallGraphSolver *solver = link->value;
                if (solver->IsEnabled())
                    solver->FinalizeNode(node);
            }
        }
    }
}
}
