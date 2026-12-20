// build: ltcg
// Adding and removing call graph edges and their call sites.
#include "cg.h"

template<class T> T *__fastcall MscListNew(int, T **);

// The real finder, kept in this file so the link sees what the call leaves alone.
__declspec(noinline) tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    for (tagCALLGRAPHEDGE *e = caller->callees; e; e = e->calleeNext) {
        if (e->callee == callee)
            return e;
    }
    return 0;
}

// @ 0x101b6040 exact
tagCALLGRAPHEDGE *CgAllocCallee(tagCALLGRAPHNODE *callee)
{
    tagCALLGRAPHEDGE *edge = MscListNew<tagCALLGRAPHEDGE>((int)callee, &g_103e5f48);
    edge->callee = callee;
    return edge;
}

// @ 0x101b61b0 exact
// noinline keeps the call in CgRemoveCallSites out of line, as in the original.
__declspec(noinline) void CgRemoveOneCallSite(tagCALLGRAPHCALLSITE *site)
{
    site->next = g_103e5f4c;
    g_103e5f4c = site;
}

// @ 0x101b6020 open regalloc: the original keeps caller in esi and callee in edi and saves ecx across the pool allocation
tagCALLGRAPHEDGE *CgAllocCallEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    tagCALLGRAPHEDGE *edge = MscListNew<tagCALLGRAPHEDGE>((int)caller, &g_103e5f48);
    edge->callee = callee;
    edge->caller = caller;
    return edge;
}

// @ 0x101b5f30 exact
tagCALLGRAPHEDGE *CgAddCalleeEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE *existing = CgFindCalleeEdge(node, (tagCALLGRAPHNODE *)edge->callee);
    if (existing)
        return existing;
    edge->calleeNext = node->callees;
    node->callees = edge;
    return edge;
}

// @ 0x101b5fb0 open schedule: the compiler emits push esi / mov esi,ecx / push edi; the original pushes esi and edi before copying the arguments
tagCALLGRAPHEDGE *CgAddCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE *existing = CgFindCallerEdge(node, edge->caller);
    if (existing)
        return existing;
    edge->callerNext = node->callers;
    node->callers = edge;
    return edge;
}

// @ 0x101b6130 exact
void CgRemoveCallSites(tagCALLGRAPHEDGE *edge)
{
    tagCALLGRAPHCALLSITE *site = edge->callSites;
    do {
        tagCALLGRAPHCALLSITE *next = site->next;
        CgRemoveOneCallSite(site);
        site = next;
    } while (site);
    edge->callSites = 0;
}

// @ 0x101b61c0 exact
void CgRemoveOneCallee(tagCALLGRAPHEDGE *edge)
{
    CgRemoveCallSites(edge);
    edge->calleeNext = g_103e5f48;
    g_103e5f48 = (tagCALLGRAPHEDGE *)edge;
}
