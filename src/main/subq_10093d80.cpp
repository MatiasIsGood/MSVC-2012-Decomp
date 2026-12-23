// The thread pool's worker: sets up the thread's compiler state, then compiles work items until the queue closes.
// build: /GS
#include <excpt.h>

struct tagSYMBOL;
struct tagFUNC;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

class ThreadPool {
public:
    struct Thread {
        void *handle, *finished, *ready;
        ThreadPool *owner;
        void (__fastcall *work)(Thread *);
        unsigned index;                 // 0x14: the worker's slot
    };
};

struct MEMALLO {
    static void RegisterAllocator(MEMALLO *, unsigned long);
};

#pragma pack(push, 1)
struct SymInfo {
    int field_0;
    int field_4;
};
struct SymbolInfo {
    char field_0[0xe8];
    unsigned field_e8;
};
struct tagSYMBOL {
    char field_0[8];
    SymInfo *field_8;                   // 8
    char field_c[0x50];
    unsigned field_5c;                  // 0x5c
    char field_60[0x52];
    SymbolInfo *field_b2;               // 0xb2
};
#pragma pack(pop)

// The thread's compiler state, seen from +8 in the thread block.
struct ThreadState {
    char field_0[0x6e4];
    int inFunction;                     // 0x6e4
    char field_6e8[0xdcbc - 0x6e8];
    int line;                           // 0xdcbc: the line being compiled
    char field_dcc0[0xdd1c - 0xdcc0];
    tagSYMBOL *field_dd1c;              // 0xdd1c: the function being compiled
};
extern __declspec(thread) unsigned char tls_0[];
#define TLS_STATE ((ThreadState *)(tls_0 + 8))

struct MTDependencyGraph {
    void MarkCompleted(tagSYMBOL *sym);
};
template<class T> class WorkQueueBase {
public:
    T Dequeue();
    void MarkWorkCompleted(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};

extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

void AllocateContext();
void ResetContext();
void FreeContext();
void LiThreadEnd();
int InDPStubProcessing();
tagFUNC *ReadFunction();
void ProcessFunction(tagFUNC *);
void EmitFunction(tagFUNC *);
void endproc();
void LtcgUpdateStatus();
tagFUNC *ReadDPCInvocation();
void ProcessDPCInvocation(tagFUNC *);
void EmitDPCInvocation(tagFUNC *);
void SkipCodeGenForNonCPUFunc(tagSYMBOL *);

// @ 0x10093d80 open
void WorkerThreadMain(ThreadPool::Thread *thread)
{
    unsigned worker = thread->index;
    AllocateContext();
    __try {
        ThreadState *state = TLS_STATE;
        state->inFunction = 1;
        MEMALLO::RegisterAllocator((MEMALLO *)state, worker);
        for (;;) {
            ResetContext();
            tagSYMBOL *sym = g_WorkQueue.value->Dequeue();
            if (!sym)
                break;
            state->field_dd1c = sym;
            state->line = sym->field_8->field_4;
            if (InDPStubProcessing()) {
                tagFUNC *func = ReadDPCInvocation();
                if (func) {
                    ProcessDPCInvocation(func);
                    EmitDPCInvocation(func);
                    if (Ltcg.value)
                        LtcgUpdateStatus();
                }
            } else if (sym->field_5c & 0x10000000) {
                SkipCodeGenForNonCPUFunc(sym);
            } else {
                tagFUNC *func = ReadFunction();
                if (func) {
                    ProcessFunction(func);
                    EmitFunction(func);
                    if (Ltcg.value)
                        LtcgUpdateStatus();
                }
            }
            endproc();
            if (!sym->field_b2 || !(sym->field_b2->field_e8 & 0x400000))
                sym->field_5c |= 2;
            g_MTDependencyGraph.value->MarkCompleted(sym);
            g_WorkQueue.value->MarkWorkCompleted(sym);
        }
    } __finally {
        LiThreadEnd();
        FreeContext();
    }
}
