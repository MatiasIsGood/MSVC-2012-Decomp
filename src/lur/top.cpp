// Top-level loop unrolling pass (lur.obj).
#include <string.h>
#include "lur.h"

void __fastcall FgFindForwardPostDominators(tagFUNC *func);
void __fastcall SsaSetContainingBlocks(tagFUNC *func);
void __fastcall SsaClearContainingBlocks(tagFUNC *func);
void __fastcall LurClearVisited(tagFUNC *func);
int __fastcall LurClassifyNests(tagFUNC *func, tagLOOP *loop);
void __fastcall LurEndUnroll(tagFUNC *func, int unused, int flag);
void __fastcall LurInitUnroll(tagFUNC *func);
int __fastcall LurUnrollNests(tagFUNC *func, tagLOOP *loop);

enum tagMEMPOOL {};
struct tagBV { char pad_0[4]; unsigned char field_4; };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

struct FuncLoops { char pad_0[0xc]; tagLOOP *loops; };
struct ProfileInfo { char pad_0[0x48]; __int64 count; };
extern "C" ProfileInfo *g_103fa244;

extern __declspec(thread) volatile __int64 tls_ed68;
extern __declspec(thread) volatile int tls_1073c;
extern __declspec(thread) int tls_ef70;
extern __declspec(thread) void *tls_f2dc;
extern __declspec(thread) unsigned char tls_f0dc[0x100];
extern __declspec(thread) unsigned char tls_f1dc[0x100];
extern __declspec(thread) volatile int tls_dcbc;

// @ 0x100866b0 open 76% schedule: fixed LurEndUnroll(func, int, int) and moved SsaClearContainingBlocks into the else branch; with layout:0,5,7,6,8/1,2,3,4 + conv:LurEndUnroll=dead=1 only the merged memset `add esp, 0x18` (vs two `add esp, 0xc`) differs (272/275 bytes match)
void __fastcall LurUnroll(tagFUNC *func)
{
    tls_ed68 = 0;
    if (tls_1073c == 2) {
        __int64 *p = (__int64 *)&tls_ed68;
        *p = g_103fa244->count / 3;
        if (*p > 1000000)
            *p = 1000000;
    }
    tls_ef70 = 0;
    FgFindForwardPostDominators(func);
    SsaSetContainingBlocks(func);
    tagBV *bv = BvAllocPbv((tagMEMPOOL)0x16);
    bv->field_4 = 0x16;
    tls_f2dc = bv;
    memset(tls_f0dc, 0, 0x100);
    memset(tls_f1dc, 0, 0x100);
    LurClearVisited(func);
    if (LurClassifyNests(func, ((FuncLoops *)func)->loops)) {
        LurInitUnroll(func);
        LurUnrollNests(func, ((FuncLoops *)func)->loops);
        LurEndUnroll(func, 0, 1);
        tls_dcbc = 0;
    } else {
        LurEndUnroll(func, 0, 0);
        SsaClearContainingBlocks(func);
    }
}
