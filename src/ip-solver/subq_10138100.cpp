// @ 0x10138100 open 37% partial: only the caller-list walk and the entry of the edge loop are reconstructed; the virtual calls on the node, the EdgeIterator temporary and the FbvSetBit path are not
// CallGraphPass::PropagateToAllCallers: walks the caller list and propagates the node to
// every caller edge.
#include "pool.h"

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;

namespace CallGraph {
#pragma pack(push, 1)
class EdgeIterator {
public:
    tagCALLGRAPHNODE *node;
    tagCALLGRAPHEDGE *first;
    tagCALLGRAPHEDGE *last;
    unsigned char flags;
    bool operator==(const EdgeIterator &) const;
    bool operator!=(const EdgeIterator &) const;
    bool IsNull() const;
    void increment();
    void SetLast();
};
#pragma pack(pop)
EdgeIterator beginRealCallerEdge(tagCALLGRAPHNODE *);
}

#pragma pack(push, 1)
struct tagCALLGRAPHEDGE {
    union { tagCALLGRAPHEDGE *calleeNext; tagCALLGRAPHEDGE *next; };      // +0
    tagCALLGRAPHEDGE *callerNext;                                         // +4
    tagCALLGRAPHNODE *callee;                                             // +8
    tagCALLGRAPHNODE *caller;                                             // +0xc
    void *callSites;                                                      // +0x10
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHEDGE *callees;                                            // +0
    char field_4[8];
    tagCALLGRAPHEDGE *list_c;                                             // +0xc
    tagCALLGRAPHEDGE *list_10;                                            // +0x10
    char field_14[0x9f];
    unsigned char field_b3;                                              // +0xb3
};
#pragma pack(pop)

namespace InterProceduralSolver {

class UniqueCallGraphNodeList {
public:
    class iterator {
    public:
        void *field_0;
        iterator(void *_P = 0) : field_0(_P) {}
        bool operator!=(const iterator &) const;
        iterator &operator++();
    };
private:
    void *_Myhead;
    unsigned long _Mysize;
};

class CallGraphPass {
public:
    void PropagateToAllCallers(tagCALLGRAPHNODE *);
private:
    int field_0;
    UniqueCallGraphNodeList callees;    // 0x04
    UniqueCallGraphNodeList callers;    // 0x0c
    void *field_14;                     // 0x14
};

}

int __fastcall IsValidNode(void *);
void __fastcall FbvSetBit(void *, unsigned long);

void InterProceduralSolver::CallGraphPass::PropagateToAllCallers(tagCALLGRAPHNODE *node)
{
    InterProceduralSolver::UniqueCallGraphNodeList::iterator end(field_14);
    for (InterProceduralSolver::UniqueCallGraphNodeList::iterator it((void *)(*(void **)field_14));
         it != end; ++it) {
        tagCALLGRAPHNODE *caller = *(tagCALLGRAPHNODE **)((char *)it.field_0 + 8);
        if (!*(unsigned char *)caller)
            continue;
        for (CallGraph::EdgeIterator edge = CallGraph::beginRealCallerEdge(node);
             !edge.IsNull(); edge.increment()) {
            tagCALLGRAPHEDGE *e = edge.first;
            if (IsValidNode(e)) {
                FbvSetBit(0, 0);
            }
            edge.SetLast();
        }
    }
}
