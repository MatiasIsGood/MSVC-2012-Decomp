// Run from ip-solver.obj: one pass of the call-graph solver over the callee and caller lists.
#include "pool.h"

namespace InterProceduralSolver {

class UniqueCallGraphNodeList {
public:
    class iterator {
    public:
        void *field_0;
        iterator(void *_P = 0) : field_0(_P) {}
        bool operator!=(const iterator &) const;
        iterator &operator++();
        iterator &operator--();
        void *pop();
    };
    bool IsEmpty();
    iterator begin();
    iterator end();
    iterator rbegin();
    iterator rend();
private:
    void *_Myhead;
    unsigned long _Mysize;
};

class CallGraphPass {
public:
    void Run();
    void PropagateToAllCallees(void *node);
    void PropagateToAllCallers(void *node);
private:
    int field_0;
    UniqueCallGraphNodeList callees;    // 0x04
    UniqueCallGraphNodeList callers;    // 0x0c
    void *field_14;                     // 0x14
    int field_18;
    int field_1c;                       // 0x1c
    int field_20;                       // 0x20
};

}

// @ 0x10137dd0 open 83%
void InterProceduralSolver::CallGraphPass::Run()
{
    if (this->callees.IsEmpty() && this->callers.IsEmpty())
        return;
    for (UniqueCallGraphNodeList::iterator it = this->callees.rbegin(); it != this->callees.rend(); --it)
        this->PropagateToAllCallees(it.pop());
    ++this->field_1c;
    for (UniqueCallGraphNodeList::iterator it = this->callers.begin(); it != this->callers.end(); ++it)
        this->PropagateToAllCallers(it.pop());
    for (UniqueCallGraphNodeList::iterator it((void *)(*(void **)this->field_14)); it != UniqueCallGraphNodeList::iterator(this->field_14); ++it) {
        if (this->field_1c < *(int *)((char *)it.pop() + 0x10))
            return;
    }
}
