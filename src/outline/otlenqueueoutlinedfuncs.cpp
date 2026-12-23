// Puts a function on the list of outlined functions, or takes the module state of the one it came from.
class Tuple;
struct FlowBlock { char field_0[0x1c]; Tuple *first; Tuple *last; };
struct FlowGraph { FlowBlock *head; FlowBlock *tail; };
struct tagFUNC;
struct InputState { int field_0[9]; };
struct QueueEntry {
    tagFUNC *func;
    QueueEntry *next;
    InputState *state;
    char field_c[0x35];
    unsigned char optLevel;
};
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0xb2]; QueueEntry *entry; };
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    FlowGraph *graph;
    char field_c[0xdc];
    unsigned flags;
};
struct ThreadState {
    char field_0[0x6a8];
    volatile long pending;
    char field_6ac[0xdcf0 - 0x6ac];
    unsigned char optLevel;
    char field_dcf1[0xf];
    int field_dd00;
    char field_dd04[0x11534 - 0xdd04];
    QueueEntry *queue;
    char field_11538[0x34];
    long queued;
    char field_11570[0x123f4 - 0x11570];
    int field_123f4, field_123f8, field_123fc, field_12400, field_12404, field_12408, field_1240c, field_12410, field_12414, field_12418;
};
extern __declspec(thread) ThreadState tls_0;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);
extern "C" long _InterlockedExchangeAdd(long volatile *, long);
#pragma intrinsic(_InterlockedExchangeAdd)
// @ 0x101de460 exact
int OtlEnqueueOutlinedFuncs(tagFUNC *func, unsigned char outlined)
{
    int more = 0;
    tagSYMBOL *sym = func->sym;
    if (!tls_0.queued)
        return 0;
    sym->entry->func = func;
    if (outlined) {
        tls_0.queued++;
        sym->entry->next = tls_0.queue;
        func->flags |= 0x400000;
        FgBuildNullFlowGraph(func, func->graph->head->first, func->graph->tail->last, 0);
    } else {
        tls_0.optLevel = sym->entry->optLevel;
        InputState *state = sym->entry->state;
        tls_0.field_123f4 = state->field_0[0];
        tls_0.field_123f8 = state->field_0[1];
        tls_0.field_123fc = state->field_0[2];
        tls_0.field_12404 = state->field_0[3];
        tls_0.field_12408 = state->field_0[4];
        tls_0.field_1240c = state->field_0[5];
        tls_0.field_12414 = state->field_0[6];
        tls_0.field_12418 = state->field_0[7];
        tls_0.field_12410 = state->field_0[8];
    }
    _InterlockedExchangeAdd(&tls_0.pending, tls_0.queued);
    if (CGnodes.value && !tls_0.field_dd00)
        more = 1;
    return more;
}
