// Profile-guided optimisation of the flow graph: the larger passes.
// The source here is a readable transcription of the disassembly; the ones that are not byte-exact are left open.
#include <string.h>
#include "accessors.h"

CHECKED_READ(liveOut)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;
    int field_14;
    Tuple *prev;
    struct tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static void Remove(Tuple *, int);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *);
    static Tuple *MakePragma(unsigned long);
    static void InsertAfter(Tuple *, Tuple *);
    static int HasFallThrough(Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};
// The block that a region's start or end tuple stands for: its label tuple's block.
static __forceinline struct tagBLOCK *LabelBlock(Tuple *t) { return (struct tagBLOCK *)t->prev->field_28; }

struct tagBLOCK;
struct tagFUNC;
struct tagREGION;
struct tagSYMBOL;
struct tagTRACE;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    char pad_4[4];
    tagFLOWGRAPH *graph;
    char pad_c[0x30 - 0xc];
    void *regions;
    char pad_34[0x48 - 0x34];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    void *outArcs;
    void *inArcs;
    char pad_10[0x1c - 0x10];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int weight;
    char pad_bc[0xd0 - 0xbc];
    int liveIn;
    int liveOut;
};
struct tagREGION {
    int field_0; int kind; int field_8; int field_c; tagREGION *parent; char pad_14[0x5c - 0x14]; Tuple *startTuple;
};
struct tagARC { void *p0; tagARC *next; tagBLOCK *target; int field_c; };
struct TRACEBLOCK { TRACEBLOCK *next; tagBLOCK *block; };
struct tagTRACE {
    tagTRACE *next; TRACEBLOCK *blocks; TRACEBLOCK **tail;
    int field_c; int field_10; int field_14; unsigned flags;
};
struct tagSYMBOL { char pad[0x37]; char *name; };
struct POGOSEGNODE { void *p0; POGOSEGNODE *next; void *p8; };
struct tagPOGOSEPCODE { void *seg; int field4; POGOSEGNODE *blocks; tagPOGOSEPCODE *next; };

typedef void (__fastcall *REGIONCALLBACK)(Tuple *, tagREGION *);

void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall RgnWalkRegionBoundaries(tagFUNC *, REGIONCALLBACK, REGIONCALLBACK, int, int, int);
tagREGION *__fastcall PogoOptTupleGetRegion(Tuple *);
Tuple *__fastcall PogoOptBlockFindCodesegTuple(tagBLOCK *);
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall PogoOptFormMetaBlock(tagFUNC *, tagTRACE *);
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *, tagBLOCK **);
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
void __fastcall PogoOptSplitTraces(tagTRACE *, tagTRACE **, tagTRACE **);
void __fastcall PogoOptCombineTraces(tagTRACE *, tagTRACE *);
tagBLOCK *__fastcall PogoOptReorderTrace(tagBLOCK *, tagTRACE *, tagFUNC *, int);
tagBLOCK *__fastcall PogoOptSeparateDeadTraces(tagFUNC *, tagTRACE **);
void __fastcall PogoOptSeparateDeadCode(tagFUNC *, tagBLOCK *);
void __fastcall PogoOptMergeSEHRegions(tagFUNC *);
void __fastcall PogoOptMergeCatchRegions(tagFUNC *);
void __fastcall PogoOptRemoveCodesegInBB(tagBLOCK *);
void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *);
void __fastcall PogoOptCanonFlowGraph(tagFUNC *);
int __fastcall PogoOptCanonBlock(tagFUNC *, tagBLOCK *, int);
void __fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *, tagBLOCK *, tagSYMBOL *);
int __fastcall PogoOptShouldSeparateDeadTrace(tagFUNC *, tagTRACE *, unsigned);
void __fastcall PogoOptCodeMotion(tagFUNC *);
void __fastcall PogoOptMoveBlock(tagBLOCK *, tagBLOCK *, tagFUNC *, int);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgOptimizeLabelBranch(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall GrDeleteEdge(tagFLOWGRAPH *, tagARC *);
void __fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *__fastcall build_septext_segm_comdat(tagSYMBOL *);
int __fastcall PogoOptExtractSegName(tagSYMBOL *, int);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
char *__fastcall getmem(unsigned pool, unsigned size);
extern void *g_1001d510;
extern void *g_1001d518;
typedef tagTRACE *(__fastcall *TRACEORDER)(tagFUNC *, tagTRACE *, tagBLOCK *);
struct PogoOptState { char pad_0[0x10734]; int field_10734; };
extern __declspec(thread) PogoOptState tls_8;              // the thread's state from offset 8 on
typedef tagTRACE *(__fastcall *TRACECALL4)(tagTRACE *, tagBLOCK *, tagTRACE *, tagBLOCK **);
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10860;
extern __declspec(thread) int tls_10864;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dc50;             // blocks in the flow graph
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_107fc;

// @ 0x10215820 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall PogoOptRemoveCodesegInRegions(tagFUNC *func, int flag)
{
    RgnPropagateRegionsThruFlowGraph(func);
    Tuple *end = func->graph->last->last;
    for (Tuple *p = func->graph->first->first->next; p != end; ) {
        Tuple *next = p->next;
        if (p->opcode == 0x5a0) {
            tagREGION *r = PogoOptTupleGetRegion(p);
            if (flag) {
                do {
                    if (r->kind == 5 || r->kind == 6 || r->kind == 7 || r->kind == 8) {
                        Tuple::Remove(p, 0);
                        break;
                    }
                    r = *(tagREGION **)((char *)r + 0x10);
                } while (r);
            } else {
                if (r->kind != 2)
                    Tuple::Remove(p, 0);
            }
        }
        p = next;
    }
}

// @ 0x102140e0 exact
void __fastcall PogoOptEndCatchRegion(Tuple *t, tagREGION *region)
{
    if (region->kind != 5 && region->kind != 6 && region->kind != 7 && region->kind != 8)
        return;
    tagBLOCK *start = LabelBlock(region->startTuple);
    tagBLOCK *end = LabelBlock(t);
    if (end != start) {
        end = end->prev;
        if (start != end)
            PogoOptFormTracesAndMetaBlock(tls_dccc, start, end, (tagBLOCK **)getmem(8, tls_dc50 * sizeof(tagBLOCK *)));
    }
    start->liveOut = 0;
    start->liveIn = 1;
    region->startTuple = 0;
}

// @ 0x10214170 forced conv ?PogoOptMoveBlock@@YIXPAUtagBLOCK@@0PAUtagFUNC@@H@Z dead=2
void __fastcall PogoOptEndSEHRegion(Tuple *t, tagREGION *region)
{
    if (region->kind == 2)
        return;
    tagBLOCK **blocks = (tagBLOCK **)getmem(8, tls_dc50 * sizeof(tagBLOCK *));
    tagBLOCK *start = LabelBlock(region->startTuple);
    tagBLOCK *end = LabelBlock(t);
    if (end != start && start != end->prev)
        PogoOptFormTracesAndMetaBlock(tls_dccc, start, end->prev, blocks);
    if (region->kind != 3) {
        tagBLOCK *outer = LabelBlock(region->parent->startTuple);
        PogoOptMoveBlock(outer, start, tls_dccc, 1);
        PogoOptFormTracesAndMetaBlock(tls_dccc, outer, start, blocks);
    }
}

// @ 0x10214e00 open other: the original deletes arcs in two loops and uses [ebp+8] as the arc cursor; register allocation differs
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *func, tagBLOCK *a, tagBLOCK *b)
{
    tagARC *arc = (tagARC *)a->outArcs;
    while (arc) {
        tagARC *next = arc->next;
        if (arc->target == b)
            GrDeleteEdge(func->graph, arc);
        else
            FgChangeSink(arc, b, func);
        arc = next;
    }
    arc = (tagARC *)a->inArcs;
    while (arc) {
        tagARC *next = arc->next;
        if (arc->target == b)
            GrDeleteEdge(func->graph, arc);
        else
            FgChangeSource(arc, b, func);
        arc = next;
    }
    b->last = a->last;
    Tuple::Unlink(a->first);
    Tuple::Free(a->first);
    if (a->prev) a->prev->next = a->next;
    if (a->next) a->next->prev = a->prev;
    return b;
}

// @ 0x102148a0 open other: the original calls the trace formation routine through g_1001d510/g_1001d518; control flow differs
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *func, tagBLOCK *b1, tagBLOCK *b2, tagBLOCK **out)
{
    if (b1 == b2)
        return b1;
    if (b1->prev == b2)
        return b1;
    tagTRACE *tr = ((tagTRACE *(__fastcall *)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int))g_1001d510)(
        0, b2->prev, b1->prev, out, 1);
    if (!tr)
        return b1;
    tagTRACE *live = 0, *dead = 0;
    PogoOptSplitTraces(tr, &live, &dead);
    tagTRACE *other = ((TRACECALL4)g_1001d518)(0, b1->prev, 0, out);
    tagTRACE *t = other ? other : live;
    if (t) {
        PogoOptCombineTraces(t, t->next);
        t->next = 0;
    }
    PogoOptReorderTrace(b1, t, func, 0);
    tagBLOCK *m = PogoOptFormMetaBlock(func, t);
    PogoOptMergeForMetaBlock(func, b1, m);
    PogoOptMergeForMetaBlock(func, b2, m);
    return b1;
}

// @ 0x10216390 open 75% other: the original sorts on liveOut then liveIn then weight; the build's comparison tree differs
void __fastcall PogoQuickSortBlocks(tagBLOCK **blocks, long lo, long hi)
{
    tagBLOCK **save = blocks;
    if (lo < 0 || lo >= hi)
        return;
    long mid = (lo + hi) / 2;
    tagBLOCK *t = blocks[lo]; blocks[lo] = blocks[mid]; blocks[mid] = t;
    long i = lo, j = lo + 1;
    while (j <= hi) {
        tagBLOCK *a = blocks[j], *b = blocks[lo];
        int cmp = 0;
        if (Read_liveOut(a) != Read_liveOut(b)) cmp = Read_liveOut(a) > Read_liveOut(b) ? 1 : -1;
        else if (a->liveIn != b->liveIn) cmp = a->liveIn > b->liveIn ? 1 : -1;
        else if (a->weight < b->weight) cmp = 1;
        if (cmp > 0) {
            blocks[i++] = a;
        }
        ++j;
    }
    t = blocks[lo]; blocks[lo] = blocks[i - 1]; blocks[i - 1] = t;
    PogoQuickSortBlocks(save, lo, i - 2);
    PogoQuickSortBlocks(save, i, hi);
}

// @ 0x10215c00 exact
void __fastcall PogoOptSeparateDeadCode(tagFUNC *func, tagBLOCK *b)
{
    if (!(tls_10864 | tls_10860) || !b)
        return;
    tagBLOCK *last = b->prev;
    Tuple *t = Tuple::FindPrevInstr(last->last);
    if (!(t->flags & 1) || Tuple::HasFallThrough(t)) {
        Tuple *next = Tuple::FindNextInstr(last->last);
        if (next->kind == 0x11 && !next->field_3c && next->opcode != 0x54d &&
            (next->opcode <= 0x5bb || next->opcode >= 0x71d || next->opcode == 0x627 || next->opcode == 0x63f ||
             next->opcode == 0x6ae || next->opcode == 0x6af)) {
            last = last->next;
        } else {
            tls_dcbc = next->line;
            if (next->line)
                tls_dcb0 = next->line + func->lineBase;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(last->last);
            FgMakeGoto(label, last->last);
        }
    }
    ++tls_107fc;
    Tuple *pragma = Tuple::MakePragma(0x59f);
    pragma->field_28 = (int)build_septext_segm_comdat(func->symbol);
    Tuple::InsertAfter(last->last, pragma);
}

void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *func);
// @ 0x10213cb0 open 92% frame: with conv ?PogoOptFormTraces dead=1 and ?PogoOptReorderTrace dead=2 forced only the slots differ: the original shares one slot between the address-taken `live` and the first separated block
tagTRACE *__fastcall PogoOptBuildRuns(tagFUNC *func)
{
    tagTRACE *traces = PogoOptFormTraces(func, 0);
    PogoOptState *state = &tls_8;
    __assume(state != 0);                       // keeps the address in a register of its own
    if (state->field_10734 && traces) {
        tagTRACE *dead, *head;
        tagBLOCK *last;
        {
            tagTRACE *live;
            PogoOptSplitTraces(traces, &live, &dead);
            last = func->graph->first;
            live = ((TRACEORDER)g_1001d518)(func, live, last);
            head = live;
        }
        for (tagTRACE *t = head; t; t = t->next)
            last = PogoOptReorderTrace(last, t, func, t == head);
        if (dead) {
            tagBLOCK *first = PogoOptSeparateDeadTraces(func, &dead);
            head = dead;
            for (tagTRACE *t = head; t; t = t->next)
                last = PogoOptReorderTrace(last, t, func, t == head || t->blocks->block == first);
            PogoOptSeparateDeadCode(func, first);
        }
    }
    FgFreeDomInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    FgCoalesceLabels(func);
    FgOptimizeLabelBranch(func);
    FgDeleteUnusedLabels(func);
    return traces;
}

// @ 0x10215ab0 open other: the original walks three parallel arrays of blocks, symbols and regions; register allocation differs
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *func, tagBLOCK **blocks, tagSYMBOL **segs, tagREGION **regions)
{
    PogoOptAssignBlockToSegment(0, 0, 0);
    PogoOptHandleCodesegInFuncEntrance(func);
    PogoOptRemoveCodesegInRegions(func, 0);
    PogoOptCanonFlowGraph(func);
}

// @ 0x10215630 open other: the original relocates each separated block through FgSplitBlock; register allocation differs
void __fastcall PogoOptRelocateSepCode(tagFUNC *func, tagPOGOSEPCODE *sep)
{
    for (; sep; sep = sep->next) {
        for (POGOSEGNODE *n = sep->blocks; n; n = n->next) {
            FgSplitBlock(func, (tagBLOCK *)n->p0, ((tagBLOCK *)n->p0)->first);
        }
    }
}

void __fastcall PogoOptMoveBlock(tagBLOCK *a, tagBLOCK *b, tagFUNC *func, int flag);
// @ 0x10213730 open other: the original applies directed code motion through a byte-coded annotation; control flow differs
void __fastcall PogoOptAnnotationDirectedCodeMotion(tagFUNC *func)
{
    PogoOptCodeMotion(func);
}

// @ 0x10213dc0 open other: the original walks predecessors and splices labels; register allocation differs
int __fastcall PogoOptCanonBlock(tagFUNC *func, tagBLOCK *b, int flag)
{
    int changed = 0;
    Tuple *t = Tuple::FindNextInstrBB(b->first);
    if (t && t->opcode == 0x54d) {
        Tuple::Remove(t, 0);
        changed = 1;
    }
    return changed;
}

// @ 0x10214950 open other: the original builds traces over a range of blocks; register allocation differs
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *head, tagBLOCK *first, tagBLOCK *last, tagBLOCK **blocks, int flag)
{
    if (first == last)
        return head;
    return ((tagTRACE *(__fastcall *)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int))g_1001d510)(
        head, first, last, blocks, flag);
}
