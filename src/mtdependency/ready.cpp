// build: ltcg /Ob1 /Zc:wchar_t-
#include <intrin.h>

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x5c];
    long instantiationFlags;
    char field_60[0x20];
    tagSYMBOL *nextEntry;
    char field_84[0x26];
    void *field_aa;
    unsigned char flags_ae;
    char field_af[0xb];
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
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void assert(const unsigned short *, int);

class MTDependencyGraph {
    int field_0;
    tagSYMBOL *first;
    bool field_8, field_9;
    static bool HasPogoThunk(tagSYMBOL *);
    static tagSYMBOL *FindNextEntryMarkedForInstantiation(tagSYMBOL *);
    int MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *);
public:
    bool UseCallGraphDependencies();
    void MarkForInstantiation(tagSYMBOL *);
    bool MarkFirstInitializerReady();
};

// LTCG sees that completing an edge needs only its destination.
int MTDependencyGraph::MarkEdgeCompleted(tagSYMBOL *, tagSYMBOL *to)
{
    long left = InterlockedDecrement(&to->pendingEdges);
    if (!left)
        g_WorkQueue.value->Enqueue(to);
    return left;
}

int SSMarkIsInstantiate(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->instantiationFlags, 5);
}

tagSYMBOL *MTDependencyGraph::FindNextEntryMarkedForInstantiation(tagSYMBOL *sym)
{
    while (sym && !(sym->instantiationFlags & 0x20))
        sym = sym->nextEntry;
    return sym;
}

// @ 0x100f4a30 exact
bool MTDependencyGraph::UseCallGraphDependencies()
{
    return !field_9;
}

// @ 0x100f4a90 forced 0,4/1,2,3; speed off
bool MTDependencyGraph::HasPogoThunk(tagSYMBOL *sym)
{
    return PogoMasterFlag.value && sym->field_aa && (sym->flags_ae & 8);
}

// @ 0x100f1900 exact
void MTDependencyGraph::MarkForInstantiation(tagSYMBOL *sym)
{
    if (SSMarkIsInstantiate(sym) && g_WorkQueue.value)
        MarkEdgeCompleted(0, sym);
}

bool MTDependencyGraph::MarkFirstInitializerReady();