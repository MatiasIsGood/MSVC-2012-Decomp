// @ 0x100b63f0 open 82% frame: the original has the double-aligned frame (and esp,-8; sub esp,0x14) that no source gives without forcing, and the option-bit locals/registers are allocated differently; block order is profile-driven
#include "tuple.h"

struct tagBLOCK;
struct tagLOOP;
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    tagBLOCK *prev;        // 0x04
    char field_8[0x10];
    unsigned field_18;     // 0x18
    char field_1c[0x8c];
    tagLOOP *loop;         // 0xa8
    char field_ac[0xc];
    int number;            // 0xb8
};
struct tagLOOP {
    tagLOOP *next;         // 0x00
    tagLOOP *nested;       // 0x04
    char field_8[8];
    tagBLOCK *header;      // 0x10
    tagBLOCK *latch;       // 0x14
};
struct tagFUNC {
    tagBLOCK *entry;       // 0x00
    int field_4;           // 0x04
    FlowGraph *graph;      // 0x08
    tagLOOP *loops;        // 0x0c
    char field_10[0xd4];
    unsigned field_e4;     // 0xe4
};
enum LG_OPTIONS { LG_NONE = 0 };

extern __declspec(thread) int tls_ed00;    // maximum loop nest level
extern __declspec(thread) int tls_ed04;    // fixup-tails enum
extern __declspec(thread) int tls_dcbc;    // line offset
extern __declspec(thread) int tls_1073c;   // PGO mode
int LgFlowGraphMayHaveLoops(tagFUNC *func);
int LgFindLoops(tagFUNC *func, int ztrip);
void LgFixupTails(tagLOOP *, tagFUNC *);
void FgNumberBlocksHelper(FlowGraph *, tagBLOCK *, int);
int LgRemoveBreakBlocks(tagLOOP *, tagFUNC *);
int LgRemoveBreakBlocks1(tagLOOP *, tagFUNC *);
int LgZtripTest(tagLOOP *, tagFUNC *);
int LgZtripTest1(tagLOOP *, tagFUNC *);
void LgFindExitBlocks(tagLOOP *, tagFUNC *, int);
void LgFindExitBlocks1(tagLOOP *, tagFUNC *, int);
int LgMakeLandingPad(tagLOOP *, tagFUNC *);
int LgMakeLandingPad1(tagLOOP *, tagFUNC *);
int LgMakeSinkPad(tagLOOP *, tagFUNC *);
int LgMakeSinkPad1(tagLOOP *, tagFUNC *);
int FgFlowOpts(tagFUNC *);
void FgThreadDFOAndFreeDeadCode(tagFUNC *);
void FgFreeDomInfoGraph(FlowGraph *);
void FgFindDominatorsGraph(FlowGraph *);
void PogoLoopRecogDone(tagFUNC *);

// Rebuilds the loop forest of a function and the information that hangs off
// it (exit blocks, break blocks, landing/sink pads), then fixes the numbers.
void __fastcall LgBuildLoopGraph(tagFUNC *func, LG_OPTIONS options)
{
    int changed = 0;
    int r;
    tagLOOP *l;
    unsigned char opt0 = (unsigned char)(options & 1);
    unsigned char opt1 = (unsigned char)((options >> 1) & 1);
    unsigned char opt2 = (unsigned char)((options >> 2) & 1);
    unsigned char opt3 = (unsigned char)((options >> 3) & 1);    tls_ed00 = 0;
    if (!LgFlowGraphMayHaveLoops(func))
        func->loops = 0;
    else
        changed = LgFindLoops(func, opt1);
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        b->field_18 &= 0xe7ffffff;
    tls_ed04 = 0;
    if (func->loops) {
        LgFixupTails(func->loops, func);
        if (tls_ed04) {
            changed = 1;
            FgNumberBlocksHelper(func->graph, func->entry, 1);
            if (func->field_e4 & 0x4800000) {
                for (l = func->loops; l; l = l->next) {
                    for (tagBLOCK *b = l->header; b != l->latch->next; b = b->next) {
                        if (b->field_18) {   // eh depth
                            break;
                        }
                    }
                }
            }
        }
    }
    if (func->loops) {
        r = 0;
        for (l = func->loops; l; l = l->next) {
            r |= LgRemoveBreakBlocks(l->nested, func);
            r |= LgRemoveBreakBlocks1(l, func);
        }
        if (r) {
            changed = 1;
            FgNumberBlocksHelper(func->graph, func->entry, 1);
        }
    }
    if (opt2) {
        r = 0;
        for (l = func->loops; l; l = l->next) {
            r |= LgZtripTest(l->nested, func);
            r |= LgZtripTest1(l, func);
        }
        changed |= r;
    }
    changed |= FgFlowOpts(func);
    if (func->loops) {
        int lp = 0, sp = 0;
        for (l = func->loops; l; l = l->next) {
            LgFindExitBlocks(l->nested, func, 2);
            LgFindExitBlocks1(l, func, 1);
        }
        for (l = func->loops; l; l = l->next) {
            lp |= LgMakeLandingPad(l->nested, func);
            lp |= LgMakeLandingPad1(l, func);
        }
        for (l = func->loops; l; l = l->next) {
            sp |= LgMakeSinkPad(l->nested, func);
            sp |= LgMakeSinkPad1(l, func);
        }
        changed |= lp | sp;
        if (opt0)
            FgThreadDFOAndFreeDeadCode(func);
    }
    if (changed) {
        FgFreeDomInfoGraph(func->graph);
        FgNumberBlocksHelper(func->graph, func->entry, 1);
        FgFindDominatorsGraph(func->graph);
    }
    if (opt3 && tls_1073c == 2)
        PogoLoopRecogDone(func);
    tls_dcbc = 0;
}
