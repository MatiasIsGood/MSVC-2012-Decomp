#include "handlers.h"
extern __declspec(thread) int tls_11404;
void FgFreeExistingGraph(tagFUNC *);
void RgnRethreadRegion(tagREGION *);
void RgnPostOrderTraversal(tagREGION *, void (__fastcall *)(tagREGION *));

// @ 0x10103d20 forced 0,2,1; shrinkwrap off
void RgnRethreadRegions(tagFUNC *function, int mode)
{
    FgFreeExistingGraph(function);
    if (function->flags & 0x4800000) {
        tls_11404 = mode;
        RgnPostOrderTraversal(function->root, RgnRethreadRegion);
    }
}
