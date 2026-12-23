// @ 0x10137c50 open 74% regalloc: outer solver-list walk keeps the list head in eax where we use edi/ebx; frame 0x38 vs ours; begin/end edge calls are cdecl with hidden return
// InterProceduralSolver::CallGraphPass::PropagateToAllCallees(tagCALLGRAPHNODE *)
// from ip-solver.obj: for every enabled solver, walk the real callee edges of the node
// and let the solver propagate to them.
struct tagBV;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *nextCallee;                // 0x00
    tagCALLGRAPHEDGE *nextCaller;                // 0x04
    tagCALLGRAPHNODE *caller;                    // 0x08
    tagCALLGRAPHNODE *callee;                    // 0x0c
};
struct tagCALLGRAPHNODE {
    char field_0[0xc];
    tagCALLGRAPHEDGE *callees, *callers;
    char field_14[0x78];
    unsigned field_8c;
};

void FbvSetBit(tagBV *, unsigned long);

class CallGraph {
public:
    unsigned count;                             // 0x00
    tagCALLGRAPHNODE **nodes;                   // 0x04
    bool IsValidNode(tagCALLGRAPHNODE *) const;
#pragma pack(push, 1)
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;                 // 0x00
        tagCALLGRAPHEDGE *first;                // 0x04
        tagCALLGRAPHEDGE *last;                 // 0x08
        unsigned char flags;                    // 0x0c
        void increment();
        void SetLast();
        bool operator==(const EdgeIterator &) const;
        bool operator!=(const EdgeIterator &) const;
    };
#pragma pack(pop)
};

CallGraph::EdgeIterator __cdecl beginRealCalleeEdge(tagCALLGRAPHNODE *node);
CallGraph::EdgeIterator __cdecl endRealCalleeEdge(tagCALLGRAPHNODE *node);

namespace InterProceduralSolver {

class CallGraphPass;

class CallGraphSolver {
public:
    const char *name;                           // 0x00
    CallGraphPass *pass;                        // 0x04
    char field_c[8];                            // 0x08
    virtual bool IsEnabled();
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *);
    virtual void Run(tagCALLGRAPHNODE *);
    virtual void FinalizeNode(tagCALLGRAPHNODE *);
    virtual bool PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool);
};

// A node of the solver list: next, prev, then the solver pointer.
struct SolverListNode {
    SolverListNode *next;
    SolverListNode *prev;
    CallGraphSolver *value;
};

class CallGraphPass {
    CallGraph *graph;                           // 0x00
    struct WorkList {
        tagBV *bits;
        unsigned size;
    } bottomUp, topDown;                        // 0x04, 0x0c
    SolverListNode *solversHead;                 // 0x14: sentinel node of the solver list

public:
    void PropagateToAllCallees(tagCALLGRAPHNODE *node);
};

} // namespace InterProceduralSolver

using InterProceduralSolver::CallGraphPass;
using InterProceduralSolver::CallGraphSolver;
using InterProceduralSolver::SolverListNode;

void CallGraphPass::PropagateToAllCallees(tagCALLGRAPHNODE *node)
{
    SolverListNode *end = solversHead;
    for (SolverListNode *cur = end->next; cur != end; cur = cur->next) {
        CallGraphSolver *solver = cur->value;
        if (!solver->IsEnabled())
            continue;
        CallGraph::EdgeIterator it = beginRealCalleeEdge(node);
        CallGraph::EdgeIterator last = endRealCalleeEdge(node);
        if (it == last)
            continue;
        while (it != last) {
            if (!(it.flags & 0x10)) {
                tagCALLGRAPHEDGE *edge = it.first;
                tagCALLGRAPHNODE *callee = edge->callee;
                if (graph->IsValidNode(callee)) {
                    bool a = (it.flags >> 2) & 1;
                    bool b = (it.flags >> 3) & 1;
                    if (solver->PropagateToCallee(node, edge, a, b)) {
                        FbvSetBit(bottomUp.bits, callee->field_8c & 0x7fffffff);
                        break;
                    }
                }
            }
            it.increment();
            it.SetLast();
        }
    }
}
