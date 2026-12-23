// build: ltcg /Ob1
// ip-solver.obj: CallGraphPass::Run - runs the solvers over the work lists.

struct tagBV {
    unsigned __int64 *words;
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0x8c];
    unsigned index : 31;
    unsigned : 1;
    char field_90[0x23];
    unsigned char flags;
};

namespace InterProceduralSolver {
class CallGraphPass;
class CallGraphSolver {
public:
    const char *name;
    CallGraphPass *pass;
    char field_c[4];
    unsigned passLimit;
    virtual bool IsEnabled();
};

class UniqueCallGraphNodeList {
public:
    tagBV *members;
    unsigned limit;
    struct iterator {
        UniqueCallGraphNodeList *list;
        unsigned index;
        iterator(UniqueCallGraphNodeList *owner, unsigned position)
            : list(owner), index(position) {}
        bool operator!=(const iterator &other) const;
        void operator++(int);
        void operator--(int);
        tagCALLGRAPHNODE *pop();
    };
    iterator begin();
    iterator rbegin();
    iterator end() { return iterator(this, limit); }
    iterator rend() { return iterator(this, 0); }
    bool IsEmpty();
};

namespace std {
template <class T> struct _Simple_types {};
template <class T> class _String_val {};
template <class Val> class _String_const_iterator {
public:
    void *position;
    bool operator!=(const _String_const_iterator &) const;
};
}

struct SolverLink {
    SolverLink *next, *prev;
    CallGraphSolver *value;
};
struct SolverIterator : std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > {
    SolverIterator(SolverLink *link) { position = link; }
    SolverIterator &operator++() { position = ((SolverLink *)position)->next; return *this; }
    CallGraphSolver *operator*() const { return ((SolverLink *)position)->value; }
};
struct SolverList {
    SolverLink *head;
    unsigned size;
    SolverIterator begin() { return SolverIterator((*(SolverLink *volatile *)&head)->next); }
    SolverIterator end() { return SolverIterator(head); }
};

class CallGraphPass {
    void *graph;
    UniqueCallGraphNodeList bottomUp, topDown;
    SolverList solvers;
    unsigned calleePasses, callerPasses;
public:
    void Run();
    void PropagateToAllCallees(tagCALLGRAPHNODE *);
    void PropagateToAllCallers(tagCALLGRAPHNODE *);
};

// @ 0x10137dd0 open 96%
void CallGraphPass::Run()
{
    if (!bottomUp.IsEmpty()) {
        for (UniqueCallGraphNodeList::iterator i = bottomUp.rbegin(); i != bottomUp.rend(); i--)
            PropagateToAllCallees(i.pop());
        calleePasses++;
    }
    if (!topDown.IsEmpty()) {
        for (UniqueCallGraphNodeList::iterator i = topDown.begin(); i != topDown.end(); i++)
            PropagateToAllCallers(i.pop());
        callerPasses++;
    }
    SolverIterator i = solvers.begin();
    while (i != solvers.end()) {
        CallGraphSolver *solver = *i;
        if (calleePasses < solver->passLimit)
            break;
        ++i;
    }
}
}
