// build: ltcg
// Post-process SEH scopes after lowering (except.obj): walk the tuple list of the function, keep the
// scope stack for the EH instructions and stamp every label with its try level, then publish the try
// list and release the tuple pool.
#include "tuple.h"
#include <intrin.h>

struct tagSEHINFO;
struct tagSYMBOL;
struct tagFUNC;

struct ScopeEntry {
    tagSEHINFO *info;
    ScopeEntry *next;
};

// The thread's compiler state, at fixed offsets of the TLS block; reached the way the original does:
// fs:[0x2c] gives the TLS array, tls_index the slot of this module.
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct TlsBlock {
    char field_0[0xdbec];
    ScopeEntry *top;            // 0xdbec: scope stack top
    ScopeEntry *freeList;       // 0xdbf0: free scope entries
    tagSEHINFO *tries;          // 0xdbf4: try record list
    char field_dbf8[0xdd48 - 0xdbf8];
    int sehDefaultTryLevel;     // 0xdd48
    char field_dd4c[0x123f4 - 0xdd4c];
    int wvmCodegen;             // 0x123f4
};
#define TLS ((TlsBlock *)((void **)__readfsdword(0x2c))[tls_index])

char *getmem(unsigned, unsigned);
void freemem(unsigned);
tagSEHINFO *current_try();
void except_push(tagSEHINFO *);
tagSEHINFO *find_ti(tagSEHINFO *, int);
void WvmPostProcessSEH(tagFUNC *);

struct tagSEHINFO {
    tagSEHINFO *next;       // 0
    int kind;               // 4
    int field_8;
    int level;              // 0xc
    int field_10;
    int parent;             // 0x14
    int field_18;
    tagSYM *handler;        // 0x1c
    char field_20[0x1c];
    int filterDefs;         // 0x3c
    unsigned flags;         // 0x40
    char field_44[4];
    unsigned char field_48; // 0x48
};

struct tagSYM {
    char field_0[0x37];
    Tuple *target;          // 0x37
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    int attr;               // 0x3b: try level of the label
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x10];
    Tuple *field_1c;        // 0x1c: the try list, read by the register allocator
};

static __forceinline void popScope()
{
    TlsBlock *tls = TLS;
    ScopeEntry *entry = tls->top;
    ScopeEntry *next = entry->next;
    entry->next = tls->freeList;
    tls->freeList = entry;
    tls->top = next;
}

// @ 0x101a1f40 open 80% other: profile-shaped block order and tail call; cold 0x54a handler path reconstructed approximately
void __fastcall postprocess_SEH(tagFUNC *f)
{
    Tuple *t;
    tagSEHINFO *ti;

    t = f->graph->first->first;
    for (; t != 0; t = t->next) {
        switch (t->kind) {
        case 0x14:      // pragma
            continue;
        case 0x16:      // EH instruction
            switch (t->opcode) {
            case 0x56d:     // handler start
                except_push((tagSEHINFO *)t->field_3c);
                break;
            case 0x570:     // handler end
            case 0x572:     // finally end
                popScope();
                break;
            }
            break;
        case 0x1a:      // label
            ti = current_try();
            {
                int level = ti == 0 ? TLS->sehDefaultTryLevel : ti->level;
                ((tagSYMBOL *)t->field_2c)->attr = level;
            }
            break;
        }
    }
    if (TLS->wvmCodegen)
        WvmPostProcessSEH(f);
    Tuple *u = Tuple::FindNextOpcode(f->graph->first->first, 0x54a);
    if (u != 0) {
        Tuple *v = Tuple::FindNextInstr(u);
        tagSEHINFO *info = (tagSEHINFO *)v->field_3c;
        while (info != 0) {
            Tuple::MakeBranch(0x54d, 0, info->handler->target, 0, 0, Tuple::InsertBefore, v);
            if (info->kind == 2)
                break;
            info = find_ti(TLS->tries, info->parent);
        }
    }
    f->field_1c = (Tuple *)TLS->tries;
    for (ti = TLS->tries; ti != 0; ti = ti->next)
        ti->filterDefs = 0;
    freemem(8);
    _ReadWriteBarrier();
}
