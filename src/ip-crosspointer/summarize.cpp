// build: ltcg /Ob1
struct tagBLOCK;
struct Graph { tagBLOCK *first, *last; };
struct tagFUNC { char field_0[8]; Graph *graph; };
struct tagMOD { char field_0[0x354]; int field_354; };
struct ThreadState { char field_0[0x850]; tagMOD *module; };
__declspec(thread) ThreadState tls_0;
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void FgFreeExistingGraph(tagFUNC *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class CallGraph;
struct tagCALLGRAPHNODE;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// Both predicates preserve ecx for MarkDoublePointers in the linked build.
namespace TypeSystem {
class Builder { public: int enabled; };
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
int DoTypeOptimizations()
{
    if (builder.value && builder.value->enabled)
        return 1;
    return 0;
}
}
namespace InterProceduralCrossPointer {
bool IsEnabled()
{
    if (!PogoMasterFlag.value && CGnodes.value && CallGraphInstance.value)
        return bool(Ltcg.value);
    return false;
}
unsigned long MarkDoublePointers(tagFUNC *);
void MarkBlocks(tagFUNC *, unsigned long);
void CleanMarkedElements(tagFUNC *);

// @ 0x101353e0 open 95% layout: FgBuildFlowGraphMinimal dead=1, shrinkwrap off and 0,1,2,3,8/4,5,6,7 give LAYOUT; the linked image keeps all 126 bytes together
void SummarizeFunction(tagFUNC *func)
{
    bool built = false;
    if (IsEnabled() && tls_0.module->field_354 && TypeSystem::DoTypeOptimizations()) {
        unsigned long marked = MarkDoublePointers(func);
        if (marked) {
            if (func->graph->first == func->graph->last) {
                FgBuildFlowGraphMinimal(func, false);
                built = true;
            }
            MarkBlocks(func, marked);
            CleanMarkedElements(func);
            if (built)
                FgFreeExistingGraph(func);
        }
    }
}
}
