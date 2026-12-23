// build: ltcg
// The late global-optimisation pipeline.
#include "tuple.h"

struct tagFUNC;

enum tagMEMPOOL { POOL_8 = 8, POOL_13 = 13 };
void __fastcall freemem(tagMEMPOOL);

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_ed08;
extern __declspec(thread) int tls_ed24;
extern __declspec(thread) int tls_dcbc;

void __fastcall LgoTrackZero(tagFUNC *);
void __fastcall LmdBegin(tagFUNC *);
void __fastcall SsaOptimize(tagFUNC *, int, int, int, int, int, int);
void __fastcall SsaPrunePhis(tagFUNC *);
void __fastcall LgoOptimizeBackward(tagFUNC *);
void __fastcall SsaPeeps(tagFUNC *);
void __fastcall LgoInitValueTable(tagFUNC *);
void __fastcall LgoInitFgDead(tagFUNC *);
void __fastcall LgoClearCodeVisited(tagFUNC *);
void __fastcall LgoDeadCode(tagFUNC *);
void __fastcall LgoDelete(tagFUNC *);
void __fastcall SsaOptimizeEnd(tagFUNC *);
void __fastcall LmdEnd(tagFUNC *);

// @ 0x1007bac0 open schedule: the original stores tls_ed24/tls_dcbc before the SsaOptimize pushes and takes arg4 from tls_ed24 in ecx kept across LmdBegin; this compiler schedules the stores later and uses edi/eax
void __fastcall LateGlobalOptimize(tagFUNC *func, int a2, int a3, int a4)
{
    freemem(POOL_8);
    tls_ed08 = 0;
    LgoTrackZero(func);
    LmdBegin(func);
    tls_ed24 = 1;
    tls_dcbc = 0;
    SsaOptimize(func, 0, 1, 1, 0, (int)func, 0);
    tls_dcbc = 0;
    SsaPrunePhis(func);
    tls_dcbc = 0;
    LgoOptimizeBackward(func);
    tls_dcbc = 0;
    SsaPeeps(func);
    tls_dcbc = 0;
    LgoInitValueTable(func);
    LgoInitFgDead(func);
    LgoClearCodeVisited(func);
    LgoDeadCode(func);
    LgoDelete(func);
    freemem(POOL_13);
    SsaOptimizeEnd(func);
    LmdEnd(func);
    freemem(POOL_8);
}
