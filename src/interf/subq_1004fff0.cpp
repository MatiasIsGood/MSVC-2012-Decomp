// Second, bottom-up interference pass: folds in what the callees write and read,
// collects the global SSRs the function writes and reads, and narrows the
// parameter deref sets to the parameters really touched.
#include "internal.h"

struct tagFUNC {
    void *entry;               // +0
    char field_4[4];
    void *fg;                  // +8
    char field_c[0x3c];
    int baseLine;              // +0x48
    char field_4c[0x98];
    unsigned flags_e4;         // +0xe4
};
struct tagSSR_FUNC {
    char field_0[0x58];
    void *field_58;            // +0x58
};
class BottomUpInformation {
public:
    bool get_ipNoUnknownKills();
    bool get_ipNoUnknownRefs();
    bool get_ipNoGlobalStateMods();
    bool get_ipNoGlobalStateRefs();
    struct tagSSRTREE *get_ipKilledGlobs();
    struct tagSSRTREE *get_ipRefdGlobs();
};
struct tagSSRTREE;
struct tagBV;
extern __declspec(thread) int tls_ebcc;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern int PogoFlag;

tagBV *BvAllocPbv(int);
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *, tagBV *);

// @ 0x1004fff0 open 7% partial: only the entry summary reads and the tuple-loop head are reconstructed (3761-byte body, 2005 reference is 5991 bytes); profile block order
void __fastcall ItfFuncInterf2(tagFUNC *f)
{
    if (!tls_ebcc)
        return;
    int pogoSafe = (f->flags_e4 & 0x4a00000) == 0;
    tagSSR_FUNC *entry = (tagSSR_FUNC *)f->entry;
    BottomUpInformation *info = (BottomUpInformation *)((char *)entry->field_58 + 0x50);
    int writesUnknown = !info->get_ipNoUnknownKills();
    int readsUnknown = !info->get_ipNoUnknownRefs();
    int writesAny = !info->get_ipNoGlobalStateMods();
    int readsAny = !info->get_ipNoGlobalStateRefs();
    tagSSRTREE *dstTree = info->get_ipKilledGlobs();
    tagSSRTREE *srcTree = info->get_ipRefdGlobs();
    int userDstExact = 1;
    int userSrcExact = 1;
    struct tagSSRTREE *userDstTree = 0;
    struct tagSSRTREE *userSrcTree = 0;
    tagBV *dstPas = BvAllocPbv(8);
    tagBV *srcPas = BvAllocPbv(8);
    tagBV *dstSyms = BvAllocPbv(8);
    tagBV *srcSyms = BvAllocPbv(8);
    SsrTreePopulateBvSyms(dstTree, dstSyms);
    SsrTreePopulateBvSyms(srcTree, srcSyms);
    tagBV *userDstSyms = BvAllocPbv(8);
    tagBV *userSrcSyms = BvAllocPbv(8);
    void *recCalls = 0;
    (void)writesAny;
    (void)readsAny;
    (void)userDstExact;
    (void)userSrcExact;
    (void)userDstTree;
    (void)userSrcTree;
    (void)userDstSyms;
    (void)userSrcSyms;
    (void)recCalls;
    (void)pogoSafe;
    (void)writesUnknown;
    (void)readsUnknown;
    (void)dstPas;
    (void)srcPas;

    Tuple *t;
    for (t = *(Tuple **)(*(char **)((char *)f + 8) + 0x1c); t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->line) {
            tls_dcbc = t->line;
            tls_dcb0 = f->baseLine + t->line;
        }
        if (t->opcode == 0x58d) {
            do
                t = t->next;
            while (t->opcode != 0x58d);
            continue;
        }
        // asm / throw / side-effecting intrinsic, call summaries, parameter
        // deref sets and the recursive-call list: not reconstructed.
    }
}
