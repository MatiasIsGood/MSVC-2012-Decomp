// Profile-guided flow-graph fixes and count propagation (pogofg.obj).
#include "fleet/pogofg_s048.h"

// Whether two conditional branches can share a tail.
// @ 0x1020ed50 exact
int __fastcall PogoFgTailMergeCondBranch(Tuple *tuple)
{
    PogoCounts *c = ((PogoTuple *)tuple)->counts;
    return c && (__int64)c->pairA < (__int64)c->pairC;
}

// Adjust the two counts of an inverted loop.
// @ 0x1020b410 exact
void __fastcall PogoFgFixLoopInversion(Tuple *first, Tuple *second)
{
    PogoTuple *a = (PogoTuple *)first, *b = (PogoTuple *)second;
    PogoCounts *ac = a->counts, *bc = b->counts;
    ac->pairC += bc->pairA;
    ac->pairA += bc->pairC;
}

// Choose between the two ways of scaling the counts.
// @ 0x1020e2f0 exact
void __fastcall PogoFgScaleCounts(tagFUNC *func)
{
    if (tls_107c4)
        PogoFgScaleCountsPropagation(func);
    else
        PogoFgScaleCountsProbability(func);
}

// Check the checksum stored in a function, computing it on first use.
// @ 0x1020aa70 exact
long __fastcall PogoFgComputeChecksum(tagFUNC *func)
{
    if (func->checksum)
        return func->checksum;
    unsigned value = PogoFgComputeChecksumHelper(0, (Tuple *)func->graph->first->first);
    func->checksum = value ? value : 0xffffffff;
    return func->checksum;
}

// Recursive checksum over the tuples of a block chain.
// @ 0x1020aaa0 open
// regalloc: the original carries the walker in esi and hash in edi; ours differs.
long __fastcall PogoFgComputeChecksumHelper(long seed, Tuple *tuple)
{
    PogoTuple *t = (PogoTuple *)tuple;
    long h = seed;
    if (!t)
        return h;
    do {
        if (!PogoTupNeedsSimpleProbe(tuple) && !PogoTupNeedsValueProbe(tuple)) {
            if (t->kind == 0x1a) {
                PogoCounts *c = t->counts;
                tagPROBEINFO *p = c ? (tagPROBEINFO *)((char *)c + 0x2c) : 0;
                // The probe pointer is at +0x2c of the tuple, not the counts.
                p = t->probe;
                if (p && p->kind35 == 0x1f && t->opcode != 0x579 && t->opcode != 0x57b) {
                    if (t->opcode == 0x57b) {
                        h = (h << 5) | (unsigned)h >> 27;
                        h ^= t->kind;
                        if (t->opcode == 0x545) {
                            PogoTuple *s = t->src;
                            int eq = (s && s->kind == 4);
                            h = (h << 5) | (unsigned)h >> 27;
                            h ^= eq;
                        }
                    }
                }
            }
            if (t->opcode == 0x579) {
                h = PogoFgComputeChecksumHelper(h, (Tuple *)*(PogoTuple **)t->field_3c);
            }
        }
        t = (PogoTuple *)t->next;
    } while (t);
    return h;
}

// Connect a scale block to its successor.
// @ 0x1020ab30 forced frame align pad
void __fastcall PogoFgConnectScaleBlock(tagFUNC *func, tagBLOCK *from, tagBLOCK *to)
{
    // The two halves are addressed separately but tested as one 64-bit value.
    union { __int64 all; struct { unsigned lo, hi; } half; } count;
    count.all = -1;
    if (from->scaleFlag) {
        count.half.lo = from->arcLo;
        count.half.hi = from->arcHi;
    }
    tagARC *arc = FgAddArc(func, from, to);
    if (count.all != -1) {
        // The original sets this flag with a byte write.
        *(unsigned char *)&arc->field_20 = 1;
        arc->countLo = count.half.lo;
        arc->countHi = count.half.hi;
    }
}

// Expand the flow graph for scope-exit and exception flow.
// @ 0x1020b0a0 forced frame align pad
// regalloc: the original saves ecx on the stack; ours keeps func in esi.
int __fastcall PogoFgExpandFlow(tagFUNC *func)
{
    int seh = 0;
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    if (func->flags & 0x4000000)
        seh = PogoFgSimulateSEHFlow(func);
    if (func->flags & 0xa00000)
        PogoFgSimulateEHFlow(func);
    return seh;
}

void __fastcall PogoFgSimulateEHFlow(tagFUNC *func);
// Find or create a count bucket for the given (low, high) pair.
// @ 0x1020ce90 open
// other: source outline; the count pair is passed by value and hashed by its low byte.
tagPOGOCOUNTBUCKET *__fastcall PogoFgGetCountBucket(
    tagPOGOCOUNTBUCKET **table, tagPOGOCOUNTBUCKET *base,
    __int64 value, int *counter)
{
    int low = (int)value;
    int high = (int)(value >> 32);
    int hash = (unsigned char)low;
    tagPOGOCOUNTBUCKET *entry = table[hash];
    for (; entry; entry = entry->next) {
        if ((int)entry->value == low && (int)entry->field_4 == high)
            return entry;
    }
    int index = *counter;
    tagPOGOCOUNTBUCKET *slot = (tagPOGOCOUNTBUCKET *)((char *)base + index * 16);
    ++*counter;
    slot->next = table[hash];
    slot->value = low;
    slot->field_4 = high;
    table[hash] = slot;
    return slot;
}

// Merge one block into another, removing the arc between them.
// @ 0x1020d520 open
// schedule: the original hoists the count load before the branch and reloads after the calls.
void __fastcall PogoFgMergeBlockInternal(tagFUNC *func, tagBLOCK *to, tagBLOCK *from, int flag)
{
    tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)to, (tagGRAPHNODE *)from);
    if (edge)
        GrDeleteEdge((tagGRAPH *)func->graph, edge);
    int count = from->count;
    if (!flag) {
        to->count = count;
        from->count = 0;
        count = to->count;
    } else {
        tagBLOCK *cur = (tagBLOCK *)count;
        for (; cur; cur = (tagBLOCK *)cur->next)
            *(tagBLOCK **)&cur->field_8 = to;
        to->last = from->last;
    }
    Tuple::Unlink((Tuple *)from->first);
    Tuple::Free((Tuple *)from->first);
    if (from->bv)
        BvFreePbv(from->bv);
    GrDeleteNode((tagGRAPH *)func->graph, (tagGRAPHNODE *)from);
}

// Split a 64-bit-count block, copying the count to the new block.
// @ 0x1020d180 exact
tagBLOCK *__fastcall PogoFgI64SplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *tuple)
{
    tagBLOCK *b = FgSplitBlock(func, block, tuple);
    int count = block->count;
    b->count = count;
    block->count = 0;
    tagBLOCK *cur = b->count ? (tagBLOCK *)b->count : 0;
    for (; cur; cur = (tagBLOCK *)cur->next)
        *(tagBLOCK **)&cur->field_8 = b;
    FgAddArc(func, block, b);
    return b;
}

// Can a tail call be represented by a return?
// @ 0x1020a1b0 open
// layout: the original inverts the first branch and merges the two returns differently.
int __fastcall PogoFgAllowTRE(Tuple *tuple)
{
    PogoTuple *t = (PogoTuple *)tuple;
    PogoCounts *counts = t->counts;
    if (!counts)
        return 0;
    __int64 count;
    tls_107c0 = *(int *)counts;
    if (PogoGetCallInfoCount((tagPROBEINFO *)counts, POGOCALLPROBETYPES_ZERO, &count))
        return 1;
    PogoPrint(0x7f, (const char *)g_1003c960, *(int *)((char *)counts + 8));
    return 0;
}

// Forget the probability mode: clear the scale word of every label.
// @ 0x1020af50 forced reg _t$1 ecx
// regalloc: the compiler keeps the tuple walker in eax; the original uses ecx.
void __fastcall PogoFgDisengageProbabilityMode(tagFUNC *func)
{
    PogoTuple *t = func->graph->first->first;
    while (t) {
        if (t->kind == KIND_LABEL)
            t->field_38 = 0;
        t = t->next;
    }
    tls_1075c = 0;
}

// @ 0x1020a210 open
// frame: the original spills ecx for a non-tail call; ours tail-calls.
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func)
{
    int result;
    tls_10774 = 0;
    if (!tls_10744 && !tls_1074c)
        result = 0;
    else
        result = PogoFgAnnotationPropagation(func);
    return result;
}

// Does the checksum recorded in the Pogo database match this function?
// @ 0x1020f6a0 exact
int __fastcall PogoReadFG(tagFUNC *func)
{
    unsigned expected = PogoDbReadFunctionChecksum(tls_10814);
    unsigned actual = PogoFgComputeChecksum(func);
    return expected == actual;
}
