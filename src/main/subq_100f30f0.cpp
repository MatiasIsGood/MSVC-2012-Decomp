// @ 0x100f30f0 open 59% layout: the call sequence (queue ctor, graph ctor/Schedule, worker
// setup, Drain/MarkFirstInitializerReady, timing, summary, map teardown) is reconstructed from
// the listing, but the exact object sizes, the branch structure around the cold blocks and the
// Drain/timeout arguments are not pinned down.
// DoMultithreadedCompilation: runs the function work queue over the dependency graph and
// emits the codegen summary (main.obj).
struct tagSYMBOL;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct PairLarge { long first; void *second; };
template<class K, class V> class map {
public:
    void _Tidy();
    void *_Myhead;                          // 0x0
    unsigned _Mysize;                       // 0x4
};
template<class T> class _Tree_alloc {
public:
    static void _Freeheadnode(void *_Pnode);
};

template<class T> class WorkQueueBase {
public:
    WorkQueueBase();
    ~WorkQueueBase();
    void Start();
    void Stop();
    void Drain(unsigned long timeout);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {
public:
    WorkQueue();
    char field_0[0x44];
    map<tagSYMBOL *, PairLarge> summary;     // +0x44
};
class MTDependencyGraph {
public:
    MTDependencyGraph(tagSYMBOL *, bool, bool);
    void Schedule();
    bool MarkFirstInitializerReady();
    char field_0[0x10];
};
class ThreadPool {};

extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<ThreadPool *, ValidateNoWorkerWrite> g_ThreadPool;
extern int CGnodes, NoMTDependencies, WorkerThreadCount;
extern tagSYMBOL *Eentry_list;

void FinalizeWorkerThreadCount();
int BuildInitialWorklist();
void ReserveMemoryAllocatorSlots(unsigned);
void CreateWorkers(ThreadPool *, unsigned, unsigned);
void WaitForWorkers(ThreadPool *, unsigned);
template<class T> T *HeapAllocate();
void GenerateCodeGenSummary(const map<tagSYMBOL *, PairLarge> &, __int64);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64 *);

void __fastcall DoMultithreadedCompilation()
{
    WorkQueue queue;
    __int64 start, end;

    g_WorkQueue.value = &queue;
    QueryPerformanceCounter(&start);
    FinalizeWorkerThreadCount();
    MTDependencyGraph graph(Eentry_list, NoMTDependencies != 0, CGnodes != 0);
    g_MTDependencyGraph.value = &graph;
    graph.Schedule();
    if (BuildInitialWorklist() > 0) {
        if (g_ThreadPool.value == 0)
            g_ThreadPool.value = HeapAllocate<ThreadPool>();
        ReserveMemoryAllocatorSlots(WorkerThreadCount);
        CreateWorkers(g_ThreadPool.value, WorkerThreadCount, 0);
        queue.Start();
        queue.Drain(0);
        if (!graph.MarkFirstInitializerReady()) {
            queue.Stop();
            WaitForWorkers(g_ThreadPool.value, 0);
        }
    }
    QueryPerformanceCounter(&end);
    GenerateCodeGenSummary(queue.summary, end - start);
    g_WorkQueue.value = 0;
    g_MTDependencyGraph.value = 0;
    queue.summary._Tidy();
    _Tree_alloc<PairLarge>::_Freeheadnode(queue.summary._Myhead);
    queue.~WorkQueue();
}
