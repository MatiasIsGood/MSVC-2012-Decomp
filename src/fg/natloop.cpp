// Natural-loop recognition after dominators have been built.
struct tagGRAPH;
struct tagFLOWGRAPH;
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0xd8];
    unsigned flags;
};
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool);
void __fastcall GrInitDFOWalk(tagGRAPH *);
void __fastcall FgNumberBlocksDFO(tagFUNC *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
int __fastcall LpCanonicalizeLoops(tagFUNC *);
void __fastcall LpBuildLoopGraph(tagFUNC *);

// @ 0x10108730 forced 0,1,3,4,2; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void __fastcall FgNaturalLoopRecog(tagFUNC *func)
{
    FgBuildFlowGraphMinimal(func, true);
    GrInitDFOWalk((tagGRAPH *)func->graph);
    FgNumberBlocksDFO(func);
    FgFindDominatorsGraph(func->graph);
    if (func->flags & 0x4800000)
        return;
    if (LpCanonicalizeLoops(func) == 1) {
        FgFreeDomInfoGraph(func->graph);
        GrInitDFOWalk((tagGRAPH *)func->graph);
        FgNumberBlocksDFO(func);
        FgFindDominatorsGraph(func->graph);
    }
    LpBuildLoopGraph(func);
}
