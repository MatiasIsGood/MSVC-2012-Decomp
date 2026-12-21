#include "flowblocks.h"

struct StateEntry {
    struct _eh_info *info;
    int state;
    StateEntry *next;
};
struct CondVar {
    CondVar *next;
    tagSYM *sym;
};
extern __declspec(thread) CondVar *tls_db4c;
extern __declspec(thread) int tls_dbf8;
extern __declspec(thread) StateEntry *tls_dbfc;

enum tagMEMPOOL { StatePool = 0x1a };
char *getmem(unsigned, unsigned);
void freemem(tagMEMPOOL);
void GrInitUnvisited(struct tagGRAPH *);
void EhInitializeBlocks(tagFUNC *);
void EhRenameStates(tagBLOCK *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x100850e0 forced 0,2/1
void EhPushInitialState()
{
    StateEntry *entry = (StateEntry *)getmem(StatePool, sizeof(StateEntry));
    entry->info = 0;
    entry->state = -1;
    entry->next = 0;
    if (tls_dbfc)
        entry->next = tls_dbfc;
    tls_dbfc = entry;
    _ReadWriteBarrier(); // Publish the head before resetting the current state.
    tls_dbf8 = -1;
}

// @ 0x10085090 exact
void EhTopologicalEhState(tagFUNC *func)
{
    GrInitUnvisited((tagGRAPH *)func->graph);
    tls_dbfc = 0;
    freemem(StatePool);
    EhInitializeBlocks(func);
    EhPushInitialState();
    EhRenameStates(func->graph->first);
    freemem(StatePool);
}

// @ 0x10085240 exact
void EhPopState(Tuple *, tagBLOCK *)
{
    tls_dbfc = tls_dbfc->next;
    if (tls_dbfc->info)
        tls_dbf8 = tls_dbfc->state;
    else
        tls_dbf8 = -1;
}

// @ 0x1018e970 forced 0,3,4,6,7,1,2/5
int SymIsEHCondVar(tagSYM *sym)
{
    for (CondVar *item = tls_db4c; item; item = item->next)
        if (item->sym == sym)
            return 1;
    return 0;
}
