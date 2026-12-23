// @ 0x100c5790 open 9% partial: handler init block and funclet entry label/marker only; the
// catch-info state machine and the CRT call sequences are not reconstructed
#include "tuple.h"

struct _eh_try_info {
    char field_0[0x10];
    int field_10;                       // 0x10: this handler's nesting level
};
struct _catch_info {
    int field_0;                        // 0x0: type
    int field_4;
    int field_8;
    Tuple *obj;                         // 0xc
    Tuple *handlerLabel;                // 0x14
    char field_18[0x18];
    Tuple *funclet;                     // 0x30
};
struct tagFUNC;
struct tagSYMBOL;

extern __declspec(thread) int tls_dcbc, tls_dcb0, tls_dca0, tls_12984, tls_1297c;
extern __declspec(thread) Tuple *tls_12980;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) Tuple **tls_dce4;
extern __declspec(thread) Tuple **tls_dce8;
extern __declspec(thread) Tuple **tls_dcec;
extern TupleType g_103fa150;
extern TupleType g_103fa154;
extern char *g_1001ad18, *g_1001ad20;

tagSYMBOL *newlabel();
tagFUNC *EhMakeFunclet(void *, void *);
tagSYM *WvmEHMakeVar(char *, int, unsigned, int);
void InsertListAfter(Tuple *, Tuple *, Tuple *);

// An unmanaged (C++ catch) handler on the managed path: builds the funclet that reads the
// exception through the CRT helpers. t = the OPCATCH tuple, try_ = its EH try info,
// c = the EH catch info.
// catch-info state machine and the CRT call sequences are not reconstructed
void __fastcall WvmEHTransformUnmanagedHandler(Tuple *t, _eh_try_info *try_, _catch_info *c)
{
    int idx = try_->field_10 - 1;
    int noObj, catchAllObj;
    Tuple *marker;
    Tuple *L;

    if (tls_12984 == 0) {
        tls_12980 = (Tuple *)WvmEHMakeVar(g_1001ad18, 2, g_103fa150.bits & 0xfff, 0);
        tls_dce8[tls_1297c - 1] = (Tuple *)WvmEHMakeVar(g_1001ad20, 3, 4, tls_1297c - 1);
        tls_12984 = 1;
    }
    noObj = 0;
    if (c->field_0 == 0) {
        noObj = c->obj == 0;
        c->obj = 0;
        catchAllObj = !noObj;
    } else {
        catchAllObj = 0;
    }

    L = Tuple::MakeLabel(newlabel());
    c->handlerLabel = L;
    *(unsigned char *)((char *)L->sym + 0x35) = 0x54;
    *(unsigned short *)((char *)L->sym + 0x47) |= 1;
    tagFUNC *funclet = EhMakeFunclet(*(void **)tls_dccc, *(void **)((char *)tls_dccc + 0x18));
    c->funclet = (Tuple *)funclet;
    Tuple::InsertListAfter(*(Tuple **)(*(char **)((char *)funclet + 8) + 0), L, 0);
    tls_dcbc = L->line;
    if (L->line != 0) {
        tls_dcb0 = L->line + *(int *)((char *)tls_dccc + 0x48);
    }
    marker = Tuple::MakeExcept(0x588, g_103fa150);
    Tuple::InsertListAfter(L, marker, 0);
}
