// @ 0x100aa370 open 54% inline: reconstructed from the 2005 source (MSVC-2005-Decomp/c2/fg.c:256); the block-walk/unlink and the inlined pool flush (freememInl(3)/(2), same body as memallo/pool_cleanup.cpp freelst) match in shape, but the original also inlines FgInitialize/FgInsertBlock (getmem(3,0x34) graph + arc array, ~300 bytes) inside FgBuildNullFlowGraph while ours keeps a call to sub_101ae390, and register allocation/field offsets differ
// Freeing the old flow graph: drop the TK_BLOCK markers, hand the pools' free lists back to the
// allocator, then build an empty graph again (fg.obj).
#include "pool.h"

class Tuple;
struct tagBLOCK;

struct tagGRAPH {
    tagBLOCK *first;       // +0
    tagBLOCK *last;        // +4
};

struct tagFLOWGRAPH {
    tagGRAPH g;            // +0
    char pad_8[8];
    int pool;              // +0x10
    int arcSize;           // +0x14
    int field_18;          // +0x18
    void *freeArc;         // +0x1c
};

struct tagFUNC {
    void *symbol;          // +0
    int field_4;           // +4
    tagFLOWGRAPH *graph;   // +8
    char pad_c[0xd8];
    int flags;             // +0xe4
};

struct tagBLOCK {
    tagBLOCK *next;        // +0
    tagBLOCK *prev;        // +4
    char pad_8[0x14];
    Tuple *marker;         // +0x1c
    Tuple *last;           // +0x20
};

class Tuple {
public:
    void *vtable;          // +0
    Tuple *next;           // +4
    int opcode;            // +8
    unsigned char kind;    // +c
    unsigned char flags;   // +d
    unsigned char field_e; // +e
    unsigned char condition; // +f
    int f10, f14;          // +10, +14
    Tuple *prev;           // +18
};

struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *first;
    unsigned field_4, field_8, field_c, field_10;
};
struct MEMALLO {
    char pad_00[0x8];
    pool_header pools[4];          // +0x8: pool 3 at +0x44, pool 2 at +0x30
    char pad_58[0x450 - 0x58];
    unsigned field_450[47];         // +0x450
    unsigned field_50c[47];         // +0x50c
    unsigned field_5c8[47];         // +0x5c8
    char pad_644[0xdc48 - 0x644];
    unsigned field_dc48;           // +0xdc48
    unsigned field_dc50;           // +0xdc50
};

extern __declspec(thread) MEMALLO tls_0;
extern char g_103f9978[];                                   // MEMALLO::FreedPools
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *, void *);
extern "C" __declspec(dllimport) void __cdecl free(void *);

void __fastcall sub_100aa660(Tuple *);                        // Tuple::Free
char *__fastcall sub_10128440(unsigned, unsigned);            // getmem
void __fastcall sub_101ae390(tagFUNC *, Tuple *, Tuple *, int); // FgBuildNullFlowGraph

// freememInl: flush one pool's free list and clear its header.
static __forceinline void FreePool(MEMALLO *m, int i)
{
    pool_header *header = &m->pools[i];
    pool *first = header->first;
    pool *p = first;
    pool *prev = 0;
    pool *next;
    for (; p; p = next) {
        next = p->next;
        if (p->size > 0xff8) {
            if (prev)
                prev->next = next;
            else
                first = next;
            free(p);
        } else {
            prev = p;
        }
    }
    if (prev) {
        while (first) {
            next = first->next;
            InterlockedPushEntrySList(g_103f9978, first);
            first = next;
        }
    }
    header->first = 0;
    header->field_4 = header->field_8 = 0;
    header->field_c = header->field_10 = 0;
    m->field_450[i] = 0;
    m->field_50c[i] = 0;
    m->field_5c8[i] = 0;
}

void __fastcall FgFreeExistingGraph(tagFUNC *f)
{
    Tuple *end = f->graph->g.last->last;
    Tuple *t = f->graph->g.first->marker->next;
    while (t != end) {
        Tuple *cur = t;
        t = cur->next;
        if (cur->kind == 0x19) {
            if (cur->prev)
                cur->prev->next = cur->next;
            if (cur->next)
                cur->next->prev = cur->prev;
            cur->prev = 0;
            cur->next = 0;
            sub_100aa660(cur);
        }
    }
    Tuple *first = f->graph->g.first->marker;
    Tuple *last = f->graph->g.last->last;
    if (!(f->flags & 0x80000)) {
        FreePool(&tls_0, 3);
        FreePool(&tls_0, 2);
    }
    sub_101ae390(f, first, last, 0);
}
