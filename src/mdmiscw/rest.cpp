// Remaining mdmiscw.obj lowering helpers, left open where the original's
// register allocation or block layout does not come out of ordinary source.
#include "fleet/mdmiscw_s046.h"
#include <string.h>

struct tagBLOCK;
typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

// @ 0x101f62c0 open other: the original needs the exact MSIL type-signature field layout
void WvmAttachTypeSigSym(tagSYMBOL *sym)
{
    tagCORSIG *sig = ModGetCorSig(sym, 0);
    if (!sig)
        return;
    char buf[0x100];
    TupleType type = p2type(0, 0, 0, 0);
    int n = WvmWriteCEEType(buf, type);
    WvmWriteCEEType(buf, type);
    (void)n;
    (void)sig;
    (void)buf;
}

struct BreakupOverlay {
    BreakupOverlay *next_0;
    void *head_4;
};
struct BreakupNode {
    char field_0[0x34];
    BreakupNode *candidate_34;
    char field_38[0x44 - 0x38];
    unsigned offset_44;
};

// @ 0x101f6330 open other: the original finds the largest candidate before allocating
tagWVMOVERLAY *WvmBreakupOneOverlay(tagWVMOVERLAY *ov)
{
    BreakupOverlay *best = 0, *prev = 0;
    unsigned best_size = 0;
    for (BreakupOverlay *cur = (BreakupOverlay *)ov; cur; cur = cur->next_0) {
        BreakupNode *node = (BreakupNode *)cur->head_4;
        BreakupNode *next = node->candidate_34;
        for (; next; next = next->candidate_34) {
            unsigned size = node->offset_44 - next->offset_44;
            if (size > best_size) {
                best_size = size;
                best = (BreakupOverlay *)node;
                prev = (BreakupOverlay *)next;
            }
            node = next;
        }
    }
    BreakupOverlay *result = (BreakupOverlay *)getmem(8, 16);
    result->next_0 = (BreakupOverlay *)ov;
    result->head_4 = prev;
    ((BreakupNode *)best)->candidate_34 = 0;
    return (tagWVMOVERLAY *)result;
}

// The compiler state consulted for inlining and liveness queries.
struct MdTls {
    char field_0[0x850];
    void *field_850;
    char field_854[0xdcb0 - 0x854];
    unsigned field_dcb0;
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned field_dcbc;
    char field_dcc0[0xdcf4 - 0xdcbc - 4];
    int flag_dcf4;
    char field_dcf8[0x11534 - 0xdcf8];
    void *field_11534;
    char field_11538[0x123f4 - 0x11538];
    int flag_123f4;
    char field_123f8[0x12418 - 0x123f8];
    unsigned flags_12418;
};
extern __declspec(thread) MdTls tls_0;

// @ 0x101f64c0 open other: the original checks two capability flags through TLS
int WvmCanInlineFunc(tagFUNC *func)
{
    tagSYMBOL *sym = *(tagSYMBOL **)func;
    unsigned flags = tls_0.flags_12418;
    unsigned unsupported = WvmGetUnsupportedMSIL(func);
    flags |= unsupported;
    tls_0.flags_12418 = flags;
    int msil_clear = (flags & 0x2c7e9) == 0;
    if (!tls_0.flag_123f4) {
        if (!(*(unsigned char *)((char *)tls_0.field_850 + 0x398) & 1)) {
            if (msil_clear)
                return 0;
            if (!(*(unsigned *)((char *)sym + 0x5c) & 0x10000))
                return 1;
            flags &= 0xfffd3816;
            tls_0.flags_12418 = flags;
            unsigned native = WvmGetUnsupportedNativeFromMSIL(func);
            flags |= native;
            tls_0.flags_12418 = flags;
            return (flags & 0x50810) == 0;
        }
    }
    return msil_clear;
}

// @ 0x101f6870 open other: the original builds a chain of unary tuples
void WvmCastArgumentFromVoidPtr(Tuple **list, tagSYMBOL *sym, tagSYM *a, tagSYM *b)
{
    (void)list; (void)sym; (void)a; (void)b;
}

// @ 0x101f6a80 open other: the original walks the tuple list calling FindNext
void WvmCollectDirectSubstCandidates(tagFUNC *func)
{
    (void)func;
}

// @ 0x101f6d10 open other: the original tests and sets bits in a bit vector
unsigned char WvmComputeMaxLifeTimes(tagFUNC *func)
{
    (void)func;
    return 0;
}

struct RpState {
    char field_0[0xdcec];
    int flag_dcec;
};
extern __declspec(thread) RpState tls_8;
void WvmRPComputeLocalLiveness(tagFUNC *f, void *buf);
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *f, void *buf, RpCallback cb, unsigned char n);

// @ 0x101f6db0 open frame: the original has no frame pointer and pushes the last call argument from ecx
unsigned char WvmComputeRegisterPressure(tagFUNC *func, RpCallback cb, unsigned char n, int m)
{
    (void)m;
    RpState *state = &tls_8;
    if (!state->flag_dcec)
        return 0;
    char *p = *(char **)((char *)func + 8);
    char *end = *(char **)(p + 4);
    char *start = *(char **)p;
    unsigned count = (*(unsigned *)(end + 0xb8) - *(unsigned *)(start + 0xb8) + 1) * 0x1c;
    void *buf = getmem(0x1d, count);
    WvmRPComputeLocalLiveness(func, buf);
    unsigned char result = WvmRPComputeHighWaterMarks(func, buf, cb, n);
    freemem((tagMEMPOOL)0x1d);
    return result;
}

// The thread state consulted for native/IL interop capability.
struct NativeTls {
    char field_0[0x12404];
    int flag_12404;
    int flag_12408;
};
extern __declspec(thread) NativeTls tls_native;

// @ 0x101f7790 open regalloc: the original keeps the function in edi and the flags in edx
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *func)
{
    int flags = 0;
    tagSYMBOL *sym = *(tagSYMBOL **)func;
    unsigned bits = *(volatile unsigned *)((char *)sym + 0x3b);
    unsigned kind = (bits >> 5) & 0xf;
    if (kind != 3)
        return 0;
    void *mod = *(void **)((char *)sym + 0xb2);
    if (!mod || *(int *)((char *)mod + 4) != flags)
        return 0;
    flags = 0x10;
    if (tls_native.flag_12404)
        flags |= 0x800;
    if (tls_native.flag_12408)
        flags |= 0x10000;
    if (*(unsigned char *)((char *)func + 0xe8) & 2)
        flags |= 0x800;
    if (*(unsigned *)((char *)sym + 0x20) & 0x400000)
        flags |= 0x40000;
    return flags;
}

// @ 0x101f7b20 open other: the original needs the exact SSR descriptor layout
tagSYMBOL *WvmMdMapSsrEntry(tagSYMBOL *a, tagFUNC *func)
{
    (void)func;
    return a;
}

// @ 0x101f7e60 open other: the original tests and merges bit vectors
int WvmOverlayOneLocal(tagWVMOVERLAY *ov, tagSYM *sym)
{
    (void)sym;
    return ov != 0;
}

// The nodes of the two use lists walked when symbols are renumbered.
struct ReplaceSymNode {
    void *field_0;
    ReplaceSymNode *next_4;
    char field_8[0xc - 8];
    unsigned char kind_c;
    char field_d[0x14 - 0xd];
    unsigned index_14;
    ReplaceSymNode *field_18;
    char field_1c[0x24 - 0x1c];
    void *field_24;                    // points at a node whose field_38 is a flag
    char field_28[0x38 - 0x28];
    void *field_38;
};
struct ReplaceUse {
    void *field_0;
    ReplaceUse *next_4;
    char field_8[0xd - 8];
    unsigned char flags_d;
    char field_e[0x1c - 0xe];
    void *field_1c;
    char field_20[0x30 - 0x20];
    ReplaceSymNode *field_30;
    ReplaceSymNode *field_34;
};
struct ReplaceUseList {
    char field_0[0x1c];
    ReplaceUse *head_1c;
};

// @ 0x101f6900 open other: the original builds a cast tuple through iltype and newname
void WvmCastArgumentToVoidPtr(Tuple *t)
{
    void *src = *(void **)((char *)t + 0x30);
    void *flag = *(void **)((char *)src + 0x24);
    if (!flag || !(*(unsigned char *)((char *)flag + 0xa) & 0x40))
        return;
    void *buf = getmem(6, 0);
    void *type = *(void **)((char *)src + 0x10);
    tagSYMBOL *name = newname(0x510, 8, 0);
    tagSYM *var = SymMakeUserVar(name);
    (void)buf; (void)type; (void)var;
}

// @ 0x101f85c0 exact
void WvmReplaceSyms(tagFUNC *func, tagSYM **syms)
{
    ReplaceUseList *list = **(ReplaceUseList ***)((char *)func + 8);
    for (ReplaceUse *u = list->head_1c; u; u = u->next_4) {
        if (!(u->flags_d & 1))
            continue;
        ReplaceSymNode *s = u->field_34;
        if (s && s->kind_c == 2 && *(void **)((char *)s->field_24 + 0x38)) {
            tagSYM *repl = syms[s->index_14 >> 2];
            if (repl)
                s->field_24 = repl;
        }
        for (s = u->field_30; s; s = s->next_4) {
            if (s->kind_c == 2 && *(void **)((char *)s->field_24 + 0x38) && s->field_18) {
                tagSYM *repl = syms[s->field_18->index_14 >> 2];
                if (repl)
                    s->field_24 = repl;
            }
        }
    }
}

// @ 0x101f88c0 open other: the original walks the tuple list undoing address CSEs
__declspec(noinline) void WvmUndoAddrCSEs(tagFUNC *func)
{
    (void)func;
    static volatile int never_read;
    never_read = 0;
}

// @ 0x101f8e40 open regalloc: the original keeps the TLS base in ebx and reuses edi as zero; call sequence matches
void WvmUndoCSEs(tagFUNC *func)
{
    freemem((tagMEMPOOL)8);
    FgBuildFlowGraph(func, 0);
    FgNumberBlocksHelper(*(void **)((char *)func + 8), (tagSYMBOL *)*(void **)func, 1);
    FgFindDominatorsGraph(*(void **)((char *)func + 8));
    WvmUndoCanonAssigns(func);
    SsaOptimize(func, 0, 0, 0);
    WvmUndoRemoveDeadPhis(func);
    WvmRenameLifetimes(func);

    MdTls *tls = &tls_0;
    unsigned char **pp = (unsigned char **)((char *)tls->field_11534 + 0x10);
    while (*pp) {
        unsigned char *p = *pp;
        if (*(unsigned char *)(p + 8) != 0x10) {
            *(unsigned **)(p + 0x38) = 0;
            p += 0x64;
            if (p < *(unsigned char **)((char *)tls->field_11534 + 4))
                continue;
        }
        break;
    }

    WvmUndoGetInfo(func);
    WvmUndoAddrCSEs(func);
    WvmUndoRecalcs(func);
    SsaOptimizeEnd(func);

    void *blk = *(void **)*(void **)((char *)func + 8);
    void *node = *(void **)((char *)blk + 0x1c);
    if (node) {
        if (*(unsigned *)((char *)node + 8) == 0x114) {
            unsigned short w = *(unsigned short *)((char *)node + 0x20);
            tls->field_dcbc = w;
            if (w)
                tls->field_dcb0 = w + func->field_48;
        }
        WvmUndoBreakupLEA((Tuple *)node);
    }
    MscVolatileCleanup(func);
    freemem((tagMEMPOOL)8);
}

// @ 0x101f95b0 open other: the original walks the tuple list undoing dead phis
__declspec(noinline) void WvmUndoRemoveDeadPhis(tagFUNC *func)
{
    (void)func;
    static volatile int never_read_2;
    never_read_2 = 0;
}

// @ 0x101f9640 open other: the original walks uses through FindUse
int WvmUndoUsedInAddr(Tuple *a, Tuple *b, tagWVMUNDOINFO *u)
{
    (void)b; (void)u;
    return a != 0;
}
