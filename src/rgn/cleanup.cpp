// build: ltcg /Ob1
#include "handlers.h"

extern __declspec(thread) int tls_11404;
extern TupleType g_103f3360;
void FgFreeExistingGraph(tagFUNC *);
void RgnRethreadRegion(tagREGION *);
void RgnPostOrderTraversal(tagREGION *, void (__fastcall *)(tagREGION *));

// @ 0x10103d20 open 81% frame: esi is saved only on the traversal path and the root loads before the TLS store
void RgnRethreadRegions(tagFUNC *function, int mode)
{
    FgFreeExistingGraph(function);
    if (function->flags & 0x4800000) {
        tls_11404 = mode;
        RgnPostOrderTraversal(function->root, RgnRethreadRegion);
    }
}

struct Reference {
    char field_0[0x64];
    int count;
};
struct Target {
    char field_0[0x34];
    Reference *reference;
};
struct CleanupInfo {
    int field_0;
    Target *target;
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;
};
#pragma pack(pop)

// Give LTCG the unused second argument of Remove.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10098e40 forced 0,1,5,6,2,3,4; shrinkwrap off
void RgnFinishInitialEHCleanup(tagFUNC *function)
{
    Tuple *end = function->graph->exit->last;
    Tuple *next;
    for (Tuple *t = function->graph->entry->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x579) {
            Reference *ref = ((CleanupInfo *)t->inlineList)->target->reference;
            if (ref) {
                --ref->count;
                ((CleanupInfo *)t->inlineList)->target = 0;
            }
            Tuple::Remove(t, 0);
        }
    }
}

// @ 0x10188610 forced 0,1,3,4,2
void RgnCxxEhOptConstraints(tagFUNC *function)
{
    Tuple *end = function->graph->exit->last;
    Tuple *next;
    for (Tuple *t = function->graph->entry->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x548) {
            Tuple *constraint = Tuple::MakeExcept(0x576, g_103f3360);
            Tuple::InsertAfter(t->src->sym->label, constraint);
        }
    }
}
