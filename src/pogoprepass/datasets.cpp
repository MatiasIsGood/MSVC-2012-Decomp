// The profile records of a call graph node: clearing, copying, merging and updating them.
#include "datasets.h"

// A node without counts of its own is marked and gives those of its function.
static __forceinline tagPGDSIMPLECOUNTRECORD *CountsOf(tagCALLGRAPHNODE *node, tagPOGODATASET *data)
{
    tagPGDSIMPLECOUNTRECORD *counts = data->counts;
    if (!counts) {
        node->pogo->flags |= 0x10;
        counts = node->pogo->counts;
    }
    return counts;
}

// @ 0x10218290 exact
void PogoPrepClearPGDDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *data)
{
    tagPGDSIMPLECOUNTRECORD *counts = CountsOf(node, data);
    for (unsigned n = Read_pogo(node)->simpleProbes; n; --n)
        (counts++)->count = 0;
    for (unsigned n = Read_pogo(node)->valueProbes; n; --n)
        (counts++)->count &= 1;
}

// @ 0x102190e0 forced frame align pad
void PogoPrepMergePGDDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *into, tagPOGODATASET *from)
{
    tagPGDSIMPLECOUNTRECORD *intoCounts = CountsOf(node, into);
    tagPGDSIMPLECOUNTRECORD *fromCounts = from->counts;
    if (!fromCounts)
        fromCounts = node->pogo->counts;
    {
        // In a scope of its own: fromValues then takes the stack home of the parameter from.
        tagPGDVALUECOUNTRECORD *intoValues, *fromValues;
        PogoPrepMergeSimpleProbes(node->pogo->simpleProbes, intoCounts, fromCounts, &intoValues, &fromValues);
        PogoPrepMergeValueProbes(node->pogo->valueProbes, intoValues, fromValues, 1);
    }
}

static __forceinline bool HasValue(tagPROBEINFO *info, unsigned count, unsigned __int64 value)
{
    for (unsigned i = 0; i < count; ++i)
        if (value == info->records->values[i])
            return true;
    return false;
}

// @ 0x10218ea0 exact
int PogoPrepGetCombinedValueInfoSize(tagPROBEINFO *a, tagPROBEINFO *b)
{
    if (!a)
        return b->info->count;
    if (!b)
        return a->info->count;
    unsigned total = b->info->count;
    unsigned countA = a->info->count;
    for (unsigned i = 0; i < countA; ++i) {
        if (!HasValue(b, b->info->count, a->records->values[i]))
            ++total;
    }
    return total;
}

// @ 0x10218920 forced 0,1,2,3,4,5,6,7~,9,10,11,12,13,8,14,15,16,17
void PogoPrepDecideLtcgLevelCodegen()
{
    if (!FPogoOptDeadFunc.value && FPogoNotOptEditedFunc.value)
        return;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->symbol->flags & 0x800)
            continue;
        if (node->flags & 0x2000) {
            if (!FPogoOptDeadFunc.value || node->pogo->count)
                continue;
        } else {
            if (FPogoNotOptEditedFunc.value)
                continue;
            if (!FPogoOptDeadFunc.value && !node->pogo->count)
                continue;
        }
        if (!(node->flags & 0x100))
            node->flags |= 0x40000;
    }
}

// @ 0x102187d0 open 96% schedule: only the stack clean-up differs: the original pops after each memcpy, this build once after the second
tagPOGODATASET *PogoPrepCopyDataSet(tagCALLGRAPHNODE *node, tagPOGODATASET *from, unsigned pool)
{
    tagPOGODATASET *copy = PogoPrepAllocateDataSet(node, pool);
    copy->flags |= 2;
    memcpy(copy->blocks, from->blocks, node->pogo->blockCount * sizeof(__int64));
    memcpy(copy->arcs, from->arcs, node->pogo->arcCount * sizeof(__int64));
    copy->count = from->count;
    copy->dynamicInstructions = from->dynamicInstructions;
    copy->field_20 = from->field_20;
    if (from->values)
        copy->values = PogoPrepCopyValueInfo(from->values);
    copy->callers = from->callers;
    copy->counts = PogoPrepCreatePGDDataSet(node);
    PogoPrepMergePGDDataSet(node, copy, from);
    return copy;
}

// @ 0x1021a320 forced frame align pad
void PogoPrepUpdateDynInst(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee, tagPOGODATASET *data)
{
    if (!PogoPrepTotalDynInst.value)
        return;
    caller->pogo->dynamicInstructions += data->dynamicInstructions;
    callee->pogo->count -= data->count;
    callee->pogo->dynamicInstructions -= data->dynamicInstructions;
    if (data->count) {
        PogoPrepComputeStaticLiveInstDS(callee, data);
        caller->liveInstructions += data->liveInstructions - PogoInlineOverhead(0, callee);
        if (caller->liveInstructions < 0)
            caller->liveInstructions = 0;
    }
}

// @ 0x10218870 open 95%
tagPROBEINFO *PogoPrepCopyValueInfo(tagPROBEINFO *from)
{
    tagPROBEINFO *copy = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
    if (from->info->count) {
        AllocateValues(copy, from->info->count);
        CopyValues(copy, from);
    }
    return copy;
}

// Where a value is counted: with its equal, or in a new slot.
static __forceinline unsigned SlotOf(tagPROBEINFO *into, unsigned count, tagPROBEINFO *from, unsigned i)
{
    unsigned slot;
    for (slot = 0; slot < count; ++slot)
        if (into->records->values[slot] == from->records->values[i])
            return slot;
    slot = into->info->count++;
    into->records->values[slot] = from->records->values[i];
    return slot;
}

// @ 0x10219190 exact
void PogoPrepMergeValueInfo(tagPROBEINFO *into, tagPROBEINFO *from)
{
    unsigned intoCount = into->info->count;
    if (!intoCount) {
        CopyValues(into, from);
        return;
    }
    for (unsigned i = 0; i < from->info->count; ++i) {
        unsigned slot = SlotOf(into, intoCount, from, i);
        into->hits->values[slot] += from->hits->values[i];
    }
}

// @ 0x10219530 open 96%
void PogoPrepOutputValueData(tagPGDVALUECOUNTRECORD *counts, tagPGDVALUEDATARECORD *data,
                             tagPGDFUNCRECORD *function, unsigned long offset)
{
    unsigned long at;
    if (function->flags & 1)
        at = function->newSimpleProbes;
    else
        at = function->simpleProbes;
    counts = (tagPGDVALUECOUNTRECORD *)((char *)counts + (offset + at * sizeof(tagPGDVALUECOUNTRECORD)));
    for (int i = 0; i < function->valueProbes; ++counts, ++i) {
        unsigned auxCount;
        tagPGDVALUEDATARECORD *values;
        if (!(counts->packed & 1)) {
            values = data + counts->offset;
            auxCount = counts->packed >> 1;
        } else {
            values = PogoPrepReadValueCountAux(counts, &auxCount);
        }
        unsigned n = auxCount;
        PogoDbStreamQueryCb(0xb, &at);
        PogoDbStreamAppend(0xb, values, n * sizeof(tagPGDVALUEDATARECORD));
        if (counts->packed & 1) {
            counts->packed &= ~1;
            free((void *)counts->packed);
        }
        counts->packed = (counts->packed & 1) | n * 2;
        counts->offset = at >> 4;
    }
}

// @ 0x1021a000 open 82%
int PogoPrepReadValueCounts(tagFLOWGRAPH *graph)
{
    tls_107c0->valueProbes = tls_107c0->valueCount;
    if (tls_107c0->valueProbes != tls_10814->valueCount) {
        if (PogoIncrementalAllowed.value)
            return 0;
        fatal(0x133, PogoPGDName.value);
        __assume(0);
    }
    if (tls_107c0->valueProbes) {
        tagPROBEINFO **probes = (tagPROBEINFO **)getmem(8, tls_107c0->valueProbes * sizeof(tagPROBEINFO *));
        for (tagBLOCK *block = graph->blocks; block; block = block->next) {
            if (block->info->kind == 2)
                probes[block->info->probe->index] = block->info->probe;
            for (tagARCLIST *arcs = block->info->arcs; arcs; arcs = arcs->next) {
                tagARC *arc = arcs->arc;
                if (arc && arc->probeIndex)
                    probes[arc->probeIndex] = arc->probe;
            }
        }
        PogoValReadValueCountsEx(probes);
    }
    return 1;
}

// @ 0x10218fe0 exact
int PogoPrepMassageSwitchInfo(tagFLOWGRAPH *graph)
{
    for (tagBLOCK *block = graph->blocks; block; block = block->next) {
        if (block->info->kind != 2)
            continue;
        tagPROBEINFO *probe = block->info->probe;
        unsigned __int64 total = 0;
        for (tagSWITCHCASE *c = block->info->cases; c; c = c->next)
            c->count = 0;
        tagSWITCHCASE *c = block->info->cases;
        unsigned position = 1;
        for (unsigned i = 0; i < probe->info->count; ++i) {
            unsigned __int64 value = probe->records->values[i];
            if (value & 1) {
                total += probe->hits->values[i];
            } else {
                for (; value > position * 2; ++position) {
                    if (!c)
                        return 0;
                    c = c->next;
                }
                if (!c->label)
                    total += probe->hits->values[i];
                else
                    c->count = probe->hits->values[i];
            }
        }
        probe->total = total;
    }
    return 1;
}

// @ 0x10217d80 open 99%
void PogoPrepAnnotateDataSet(tagSYMBOL *symbol, tagPOGODATASET *data, tagFLOWGRAPH *graph)
{
    tagCALLGRAPHNODE *node = symbol->node;
    data->count = graph->blocks->count;
    data->field_20 = node->pogo->field_5c;
    int live = 0;
    __int64 dynamic = 0;
    for (tagBLOCK *block = graph->blocks; block; block = block->next) {
        int instructions = block->info->instructions;
        __int64 executed = block->count * instructions;
        dynamic += executed;
        if (dynamic)
            live += instructions;
        tagPROBEINFO *probe = block->info->probe;
        if (probe) {
            int arc;
            if (block->info->kind == 0 && block->info->call->flags & 0x800)
                arc = PogoInlineFoldableNum(node, block->info->call->index, block->info->call->argument);
            else if (block->info->kind == 2 && probe->flags & 1)
                arc = PogoInlineFoldableNum(node, probe->index, -1);
            else
                continue;
            if (arc >= 0 && (unsigned)arc < data->node->pogo->arcCount)
                data->arcs[arc] = executed * 2;
        }
    }
    data->dynamicInstructions = dynamic;
    data->liveInstructions = live;
    PogoPrepAddDataSetArcs(symbol, graph, data);
}
