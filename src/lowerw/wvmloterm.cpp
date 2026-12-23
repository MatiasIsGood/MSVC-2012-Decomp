// Termination of a lowering pass.
#include "fleet/lowerw_s007.h"

enum tagMEMPOOL { MEMPOOL_NINE = 9 };

void __fastcall LoClearWarnBVs();
void __fastcall freemem(tagMEMPOOL);
void __fastcall FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

struct ThreadState {
    char field_0[0x12428 - 0x0];
    int field_12428;
    char field_1242c[0x12434 - 0x1242c];
    Tuple *field_12434;
    Tuple *field_12438;
};
extern __declspec(thread) ThreadState tls_0;

struct tagBLOCK { char field_0[0x1c]; Tuple *tuples; };
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; tagFLOWGRAPH *graph; char field_c[0xd8]; unsigned flags; };

// @ 0x101ae2e0 forced reg t174 edx; reg t172 ecx
void __fastcall WvmLoTerm(tagFUNC *func)
{
    LoClearWarnBVs();
    freemem(MEMPOOL_NINE);
    unsigned flags = func->flags;
    Tuple *list = func->graph->first->tuples;
    FgBuildNullFlowGraph(func, tls_0.field_12434, tls_0.field_12438, flags & 0x80000 ? 0 : 3);
    tls_0.field_12434 = 0;
    tls_0.field_12438 = 0;
    tls_0.field_12428 = 1;
    Tuple::FreeList(list);
    tls_0.field_12428 = 0;
}
