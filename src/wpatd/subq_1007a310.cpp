// wpatd.obj: collect the SSA based information: restrict facts, constants, ranges and memory reference
// alignment. The per-instruction analysis passes are shared with other callers, so they stay out of line.
#include "tuple.h"

struct tagBV;
struct tagWPACONSTINFO {
    unsigned char kind;             // +0
    char field_1[15];
};
struct GRNODE {
    GRNODE *next;                   // +0
};
struct BLOCK {
    GRNODE g;                       // +0
    char pad_4[0x18];
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
};
struct FG {
    GRNODE *first;                  // +0
};
struct tagFUNC {
    char pad_0[8];
    FG *fg;                         // +8
    int loops;                      // +0xc
    char pad_10[0xd4];
    unsigned field_e4;              // +0xe4
};
struct WpaTls {
    char pad_0[0x850];
    char *field_850;                // +0x850
    char pad_854[0x123f4 - 0x854];
    int field_123f4;                // +0x123f4
};

extern tagWPACONSTINFO *g_103f985c;
extern __declspec(thread) WpaTls tls_wpa;
extern int PogoMasterFlag;

void WpaTDPrepareFuncForConstPropAnalysis(tagFUNC *);
void WpaTDPrepareFuncForRangePropAnalysis(tagFUNC *);
void WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *);
unsigned char WpaAnalyzeConstInfo(Tuple *, tagWPACONSTINFO *, int);
void WpaSSAConstPropOptOnFly(unsigned);
int WpaTDCollectSSAConstInfoInstr(Tuple *, int);
int WpaTDCollectMemRefAlignInfoInstr(Tuple *);

static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

// The constant analysis of one instruction: propagate a known constant, and
// note the SSA name for the on-the-fly pass when its record says it is one.
static __forceinline int CollectConstInfo(Tuple *t, int mode)
{
    unsigned char r = WpaAnalyzeConstInfo(t, g_103f985c, mode);
    if (r) {
        unsigned n = SsaNumber(t->dst);
        unsigned char kind = g_103f985c[n].kind;
        if (kind == 1 || kind == 2)
            WpaSSAConstPropOptOnFly(n);
    }
    return r;
}

// @ 0x1007a310 open 86% regalloc: the structure (prepare calls, two loops, `x = call(...) || x` flags, the
// second pass guarded per analysis) is decoded from the listing and the 2005 wpatd.c; the frame slots
// (doAlign kept in a register instead of [ebp-0x10], the second pass's accumulators in [ebp+8]/[ebp+0x10]),
// the register roles (g/t/f) and the profile's cold-block placement differ. The tls mask idiom was matched
// exactly with `~(... & 1 ? -1 : 0)`.
void __fastcall WpaTDCollectSSABasedInfo(tagFUNC *f, int, int doConst, int, int doRange)
{
    int doAlign = 1;
    int changed = 0;
    int alignChanged = 0;
    if (tls_wpa.field_123f4)
        // The all-ones mask keeps alignment off when the mode flag says so.
        doAlign &= ~(((unsigned char *)tls_wpa.field_850)[0x398] & 0x1 ? -1 : 0);
    if (doConst)
        WpaTDPrepareFuncForConstPropAnalysis(f);
    if (doRange)
        WpaTDPrepareFuncForRangePropAnalysis(f);
    if (doAlign)
        WpaTDPrepareFuncForMemRefAlignAnalysis(f);
    for (GRNODE *g = f->fg->first; g; g = g->next) {
        BLOCK *b = (BLOCK *)g;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (doConst && PogoMasterFlag != 1)
                changed = CollectConstInfo(t, !((f->field_e4 >> 11) & 1)) || changed;
            if (doAlign && PogoMasterFlag != 1)
                alignChanged = WpaTDCollectMemRefAlignInfoInstr(t) || alignChanged;
        }
    }
    if (f->loops != 0) {
        while (changed || alignChanged) {
            int thisAlign = 0;
            int thisConst = 0;
            for (GRNODE *g = f->fg->first; g; g = g->next) {
                BLOCK *b = (BLOCK *)g;
                for (Tuple *t = b->first->next; t != b->end; t = t->next) {
                    if (!(t->flags & 1))
                        continue;
                    if (changed)
                        thisConst = WpaTDCollectSSAConstInfoInstr(t, !((f->field_e4 >> 11) & 1)) || thisConst;
                    if (alignChanged)
                        thisAlign = WpaTDCollectMemRefAlignInfoInstr(t) || thisAlign;
                }
            }
            changed = thisConst;
            alignChanged = thisAlign;
        }
    }
}
