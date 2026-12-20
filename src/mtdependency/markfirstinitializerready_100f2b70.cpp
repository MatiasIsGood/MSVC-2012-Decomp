// build: ltcg /Ob1 /Zc:wchar_t-

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x5c];
    long instantiationFlags;
    char field_60[0x20];
    tagSYMBOL *nextEntry;
    char field_84[0x36];
    long pendingEdges;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T> class WorkQueueBase {
public:
    void Enqueue(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
void assert(const unsigned short *, int);

class MTDependencyGraph {
    int field_0;
    tagSYMBOL *first;
    bool field_8, field_9;
    static tagSYMBOL *FindNextEntryMarkedForInstantiation(tagSYMBOL *);
    int MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *);
public:
    bool MarkFirstInitializerReady();
    bool UseCallGraphDependencies();
};

// LTCG sees that completing an edge needs only its destination.
int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement(&to->pendingEdges);
    if (!left)
        g_WorkQueue.value->Enqueue(to);
    return left;
}

tagSYMBOL *MTDependencyGraph::FindNextEntryMarkedForInstantiation(tagSYMBOL *sym)
{
    while (sym && !(sym->instantiationFlags & 0x20))
        sym = sym->nextEntry;
    return sym;
}

// @ 0x100f2b70 forced 0,1,2,4,5/3
bool MTDependencyGraph::MarkFirstInitializerReady()
{
    tagSYMBOL *entry = FindNextEntryMarkedForInstantiation(first);
    if (!entry)
        return false;
    if (entry->pendingEdges != 1) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\mtdependency.cpp", 289);
        __assume(0);
    }
    MarkEdgeCompleted(0, entry);
    return true;
}

bool MTDependencyGraph::UseCallGraphDependencies()
{
    return !field_9;
}
