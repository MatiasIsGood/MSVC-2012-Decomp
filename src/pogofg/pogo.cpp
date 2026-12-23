// Profile-guided flow-graph lowering (pogofg.obj).
//
// These functions were not run while the compiler was profiled, so they are
// compiled for size and can in principle be matched byte for byte.  The count
// propagation uses a pair of 32-bit words (low, high) for each 64-bit count and
// a set of parallel arrays in the thread-local profile state.
//
// The bodies below are readable sketches of the algorithms.  None of them has
// been brought to a byte-exact match yet: the register allocation, block order
// and stack layout of the original are driven by the exact source expression
// order, which is not recoverable from the disassembly alone.  Each function
// is left `open` with a note naming what still differs.
#include "pogo_types.h"

void __fastcall PogoFgGatherSwitchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
int  __fastcall PogoFgFixInfiniteLoops(tagBLOCK *, tagBLOCK *);
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);
void __fastcall PogoFgCreateZeroCountProbabilities(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);

int __fastcall PogoFgFixInfiniteLoops(tagBLOCK *blk, tagBLOCK *last);
int __fastcall PogoFgSimulateSEHFlow(tagFUNC *func);
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe);
void __fastcall PogoFgThresholdComputation(tagFUNC *func);

void __fastcall PogoFgCheckCountsAux(tagFUNC *func, int arg);
int __fastcall PogoFgGatherCounts(tagFUNC *func);

void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3, __int64 scale);

int __fastcall PogoFgCheckZeroTripTestsAndCalls(tagFUNC *func, int arg);

void __fastcall PogoFgGenProbabilities(tagFUNC *func);

void __fastcall PogoFgScaleRegion(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3);

// @ 0x1020b9a0 open other: branch count gathering; register allocation differs
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    if (!blk->tuples) {
        tagPROBEINFO *pi1 = 0, *pi2 = 0;
        FgTakenNotTaken(blk, &pi1, &pi2);
        pi1->lo18 = probe->field_20;
        pi1->hi1c = probe->field_24;
        pi2->lo18 = t->field_18;
        pi2->hi1c = t->field_1c;
        blk->count += *( __int64 *)&pi1->lo18;
        blk->counted = 1;
        return;
    }

    int status = PogoGetBranchStatus(t);
    if (status == 0) {
        pogo.f10774 = 1;
    } else if (status == 1 || status == 2 || status == 3 || status == 4) {
        if (PogoBranchInverted(t) && status >= 2)
            return;
        __int64 c = 0;
        PogoGetProfileCount(t, 0, &c);
        probe->lo18 = (int)c;
        probe->hi1c = (int)(c >> 32);
    }
    if (blk->counted)
        blk->count += *( __int64 *)&probe->lo18;
    else
        blk->count = *( __int64 *)&probe->lo18;
}

// @ 0x1020b530 open other: redirected compare repair; block order differs
void __fastcall PogoFgFixRedirectedCompare(Tuple *t1, Tuple *t2, int a, int b)
{
    Tuple *probe = (Tuple *)t2->field_28;
    int kind = t1->kind;
    Tuple *other = (kind == 0x11) ? (Tuple *)t1->field_3c :
                   (kind == 0x13) ? (Tuple *)t1->field_18 : 0;
    if (b && !other)
        other = (Tuple *)t1->next;

    __int64 delta = 0;
    if (kind == 0x11 && !t1->field_3c) {
        int op = t1->opcode;
        if (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af) {
            Tuple *p = (Tuple *)(other ? other->field_28 : 0);
            while (p) {
                Tuple *q = (Tuple *)p->next;
                if (q && (q->kind == 0x11 || q->kind == 0x13)) {
                    int st = PogoGetBranchStatus(q);
                    if (st == 4)
                        delta += *( __int64 *)&q->field_28;
                }
                p = (Tuple *)p->field_4;
            }
        }
    }
    if (!delta)
        return;
    __int64 shared = 0;
    GoptFindNextCompareInstr(t1, &shared, &delta);
    PogoFgPushCountsUp(t1, shared, delta);
    if (!pogo.f10754)
        *(__int64 *)&t1->field_28 -= delta;
}

// @ 0x1020d7c0 open other: region count propagation; block order differs
void __fastcall PogoFgPropagateCountsRegion(tagFLOWGRAPH *fg, tagBLOCK *b1, tagBLOCK *b2, int arg)
{
    int n = b2->index - b1->index + 2;
    int *seen = (int *)getmem(8, n * 4);
    tagBLOCK **queue = (tagBLOCK **)getmem(8, n * 4);
    int head = 0, tail = 0;

    queue[tail++] = b1;
    seen[b1->index] = 1;
    while (head != tail) {
        tagBLOCK *cur = queue[head++ % n];
        __int64 sum = 0;
        for (Tuple *t = cur->tuples; t; t = t->next)
            sum += *( __int64 *)&t->field_28;
        if (!cur->counted) {
            cur->count = sum;
            cur->counted = 1;
        }
        if (cur->next && !seen[cur->next->index]) {
            queue[tail++ % n] = cur->next;
            seen[cur->next->index] = 1;
        }
    }
    if (!arg)
        PogoFgFixInfiniteLoops(b1, b2);
}
