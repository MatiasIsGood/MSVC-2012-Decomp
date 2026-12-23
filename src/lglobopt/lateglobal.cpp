// build: ltcg
// The late global-optimisation pipeline.
#include "tuple.h"

struct tagFUNC;

enum tagMEMPOOL { POOL_8 = 8, POOL_13 = 13 };
void __fastcall freemem(tagMEMPOOL);

// The compiler's thread-local state.
struct ThreadState {
    char pad_0[0xdcbc];
    int field_dcbc;
    char pad_dcc0[0xed08 - 0xdcc0];
    int field_ed08;
    char pad_ed0c[0xed24 - 0xed0c];
    int field_ed24;
};
__declspec(thread) ThreadState tls_0;

void __fastcall LgoTrackZero(tagFUNC *);
void __fastcall LmdBegin(tagFUNC *, int); // the original passes nothing for the int: the callee does not read it
void __fastcall SsaOptimize(tagFUNC *, int, int, int, int, int, int);
void __fastcall SsaPrunePhis(tagFUNC *);
void __fastcall LgoOptimizeBackward(tagFUNC *, int); // likewise
void __fastcall SsaPeeps(tagFUNC *, int); // likewise
void __fastcall LgoInitValueTable(tagFUNC *);
void __fastcall LgoInitFgDead(tagFUNC *);
void __fastcall LgoClearCodeVisited(tagFUNC *);
void __fastcall LgoDeadCode(tagFUNC *);
void __fastcall LgoDelete(tagFUNC *);
void __fastcall SsaOptimizeEnd(tagFUNC *);
void __fastcall LmdEnd(tagFUNC *, int); // likewise

// @ 0x1007bac0 forced conv ?LgoDeadCode@@YIXPAUtagFUNC@@@Z dead=0; conv ?SsaOptimize@@YIXPAUtagFUNC@@HHHHHH@Z dead=5; conv ?LmdBegin@@YIXPAUtagFUNC@@H@Z dead=1; conv ?LgoOptimizeBackward@@YIXPAUtagFUNC@@H@Z dead=1; conv ?SsaPeeps@@YIXPAUtagFUNC@@H@Z dead=1; conv ?LmdEnd@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall LateGlobalOptimize(tagFUNC *func, int a2, int a3, int a4)
{
    freemem(POOL_8);
    tls_0.field_ed08 = 0;
    LgoTrackZero(func);
    LmdBegin(func, 0);
    tls_0.field_ed24 = 1;
    tls_0.field_dcbc = 0;
    // The original reads the value back for the fourth argument; a plain read becomes the constant 1 here.
    SsaOptimize(func, 0, 1, *(volatile int *)&tls_0.field_ed24, 0, (int)func, 0);
    tls_0.field_dcbc = 0;
    SsaPrunePhis(func);
    tls_0.field_dcbc = 0;
    LgoOptimizeBackward(func, 0);
    tls_0.field_dcbc = 0;
    SsaPeeps(func, 0);
    tls_0.field_dcbc = 0;
    LgoInitValueTable(func);
    LgoInitFgDead(func);
    LgoClearCodeVisited(func);
    LgoDeadCode(func);
    LgoDelete(func);
    freemem(POOL_13);
    SsaOptimizeEnd(func);
    LmdEnd(func, 0);
    freemem(POOL_8);
}
