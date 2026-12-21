// Naming-state updates for reaching definitions.
#include "fleet/reachingname_s070.h"

// A node in the PAS list returned by ItfGetPas.
struct TagPasNode {
    TagPasNode *next;                           // +0
    tagSYM *sym;                                // +4
};

// @ 0x101e1900 exact
void ReachingName::ReachingNameAnalyzer::NamingStateUpdate(tagBV *a, tagBV *b, Tuple *t, unsigned bit, tagBV *d)
{
    NamingStateKill(b, t, bit);
    NamingStateGen(a, t, bit, d);
}

// @ 0x101e0e50 forced frame align pad
void ReachingName::ReachingNameAnalyzer::AnalyzeNamingDefAndCollectDefRanges()
{
    unsigned n = EnumerateRegisterAndNamedDefinitions();
    defs = (ReachingNamingDefInfo *)getmem(8, n * sizeof(ReachingNamingDefInfo));
    field_34 = n;
    ComputeGenKill();
    ComputeReachingNamingDefs();
    CollectDefRanges();
}

// @ 0x101e0e90 forced frame align pad
void ReachingName::ReachingNameAnalyzer::CollectAliasedSymDefs(tagSYM *sym, unsigned bit)
{
    tagSYM *pre = sym;
    tagBV *bv = sym->def_bv;
    if (!bv) {
        pre = OptDbg::CDbgInfoGenerator::GetPreRenameSymbol(sym);
    if (!pre || !pre->def_bv) {
        bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool_kind = 9;
        pre->def_bv = bv;
    } else {
        bv = pre->def_bv;
    }
        if (pre != sym)
            sym->def_bv = bv;
    }
    SbvSetBit(bv, bit);
}

// @ 0x101e18b0 exact
void ReachingName::ReachingNameAnalyzer::NamingStateKill(tagBV *bv, Tuple *t, unsigned bit)
{
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        if (idx >= 2) {
            ReachingNamingDefInfo *info = &defs[idx];
            if (info->field_0) {
                dbg->CollectDefRange(info, symbol, t, bit);
                info->field_14 = 0;
            }
        }
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e17b0 exact
tagBV *ReachingName::ReachingNameAnalyzer::MustOwnershipGenSet(tagBV *bv)
{
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    result->pool_kind = 9;
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        if (idx >= 2) {
            ReachingNamingDefInfo *info = &defs[idx];
            tagSYM *sym = (tagSYM *)info->field_4;
            if (sym->kind == 1 && sym->field_28 && sym->field_28->field_8 == 1) {
                tagBV *b = ReachingToMustOwnership(info);
                SbvOr(result, b);
            }
        }
        idx = SbvNextEx(0, &pos);
    }
    return result;
}

// @ 0x101e1820 open 96% schedule: counts entry=1000 bi@5.0=0:0:0 fill and speed off share the SbvNextEx call; clearing start after CollectDefRange emits xor eax,eax instead of jumping past the skip test
void ReachingName::ReachingNameAnalyzer::NamingStateGen(tagBV *bv, Tuple *t, unsigned n, tagBV *d)
{
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        ReachingNamingDefInfo *info = &defs[idx];
        unsigned char flag = 0;
        tagSYM *sym = (tagSYM *)info->field_4;
        if (d && sym->kind == 1 && sym->field_28 && sym->field_28->field_8 == 1
            && !SbvTestBit((tagBV *)d, (unsigned long)sym->field_18))
            flag = 1;
        unsigned start = info->field_14;
        if (start && info->field_c != flag) {
            dbg->CollectDefRange(info, symbol, t, n);
            start = 0;
        }
        if (!start) {
            info->field_14 = (unsigned)t;
            info->field_10 = n;
            info->field_c = flag;
        }
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e1930 open regalloc: original reserves 24 bytes of locals and spills c to [ebp-0xc], keeping result in edi and b in esi; this build reserves 16 bytes, keeps c in edi and result in esi, and inlines the end-iterator comparison
tagBV *ReachingName::ReachingNameAnalyzer::ReachingToMustOwnership(ReachingNamingDefInfo *info)
{
    tagSYM *sym = (tagSYM *)info->field_4;
    SymFieldC *c = sym->field_28->field_c;
    tagSYM *b = sym->field_24;
    SymRegPair key(b->field_20, c->field_20);
    MustOwnershipMap::iterator it = mustOwnership.lower_bound(key);
    MustOwnershipMap::iterator end = mustOwnership.end();
    if (it != end)
        return it->second;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    result->pool_kind = 9;
    if (((tagSYM *)info->field_0)->def_bv || b->def_bv) {
        SbvCopy(result, c->def_bv);
        SbvAnd(result, c->def_bv);
    }
    mustOwnership[key] = result;
    return result;
}

// @ 0x101e1200 forced frame align pad
void ReachingName::ReachingNameAnalyzer::ComputeReachingNamingDefs()
{
    int changed;
    GrInitDFOWalk((tagGRAPH *)field_24->blocks);
    tagBLOCK *block = field_24->blocks->head;
    while (block) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool_kind = 9;
        block->bv_38 = bv;
        block->bv_3c = SbvCreateFrom(block->bv_2c);
        block = block->next;
    }
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool_kind = 9;
    do {
        changed = 0;
        block = field_24->blocks->head;
        while (block) {
            SbvFreeList(tmp);
            for (ReachingEdge *edge = block->field_8; edge; edge = edge->next)
                SbvOr(tmp, edge->target->bv_3c);
            if (!SbvCmp(tmp, block->bv_38)) {
                SbvCopy(block->bv_38, tmp);
                SbvUnionMinus(block->bv_3c, tmp, block->bv_34, block->bv_2c);
                changed = 1;
            }
            block = block->next;
        }
    } while (changed == 1);
    SbvFree(tmp);
}

// @ 0x101e1140 open frame: the original reserves two dummy push ecx slots and rotates the outer block loop with a jmp to the bottom plus an extra cmp esi,edi check after allocation; this build uses sub esp,0xc and falls through, 26 bytes shorter
void ReachingName::ReachingNameAnalyzer::ComputeGenKill()
{
    tagBLOCK *first = field_24->blocks->head;
    tagBLOCK *block = first;
    while (block) {
        block->bv_2c = BvAllocPbv((tagMEMPOOL)9);
        block->bv_2c->pool_kind = 9;
        block->bv_34 = BvAllocPbv((tagMEMPOOL)9);
        block->bv_34->pool_kind = 9;
        Tuple *start = Tuple::FindNext(block->tuples, 0x17);
        Tuple *p = (Tuple *)start->field_2c;
        while (p) {
            RecordOneGenKill(block, start, p);
            p = p->next;
        }
        for (Tuple *t = block->tuples->next; t != block->tuples_end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                for (Tuple *u = t->dst; u; u = u->next)
                    RecordOneGenKill(block, t, u);
            }
        }
        block = block->next;
    }
}

// @ 0x101e12d0 open other: the original switches on the tuple kind with a fall-through chain and rotates the PAS walk; this build uses a plain switch with ordinary loops and a different register allocation
unsigned ReachingName::ReachingNameAnalyzer::EnumerateOneDefinition(Tuple *t, unsigned count)
{
    unsigned result = 0;
    switch (t->kind) {
    case KIND_REG: {
        tagSYM *sym = OptDbg::CDbgInfoGenerator::GetNormalizedSym(t);
        if (!sym)
            result = 1;
        else if (sym->field_48 != 0) {
            for (tagSYM *chain = sym->field_44; chain; chain = chain->field_44) {
                sym = chain;
                if (!sym->field_3c)
                    sym->field_3c = BvAllocPbv((tagMEMPOOL)9);
                SbvSetBit(sym->field_3c, count + result);
                ++result;
            }
        }
        break;
    }
    case 2: {
        tagSYM *sym = (tagSYM *)(size_t)((SymInfo28 *)(size_t)t->field_24)->field_c;
        if (sym->field_48 != 0) {
            for (tagSYM *chain = sym->field_44; chain; chain = chain->field_44) {
                sym = chain;
                if (!sym->field_3c)
                    sym->field_3c = BvAllocPbv((tagMEMPOOL)9);
                SbvSetBit(sym->field_3c, count);
                ++count;
            }
        }
        result = count;
        break;
    }
    case 6:
    case KIND_PAS: {
        tagPAS *pas = ItfGetPas((unsigned long)(t->kind == 6 ? t->field_28 : t->field_24));
        for (TagPasNode *node = (TagPasNode *)pas; node; node = node->next) {
            tagSYM *sym = OptDbg::CDbgInfoGenerator::GetNormalizedSym(node->sym);
            if (sym && sym->field_48 != 0) {
                if (!sym->field_3c)
                    sym->field_3c = BvAllocPbv((tagMEMPOOL)9);
                SbvSetBit(sym->field_3c, count + result);
                ++result;
            }
        }
        break;
    }
    default:
        break;
    }
    t->prev = (Tuple *)(size_t)count;
    return result ? (count + result) : count;
}

// @ 0x101e14f0 open other: the original has three kind-specific branches (register, PAS iterator, 0xa thread-local table) with a shared tail; this build folds them into one loop and uses ordinary locals
void ReachingName::ReachingNameAnalyzer::GetGenKillSet(tagBV *a, tagBV *b, Tuple *t)
{
    unsigned long idx = (unsigned long)(size_t)t->prev;
    unsigned char kind = t->kind;

    if (kind == KIND_REG) {
        SymFieldC *base = (SymFieldC *)(size_t)t->field_28;
        if (base && base->field_20 >= 0xffffff7a && base->def_bv)
            SbvOr(a, base->def_bv);
        tagSYM *sym = OptDbg::CDbgInfoGenerator::GetNormalizedSym(t);
        if (!sym)
            return;
        unsigned line = t->line & 0xfff;
        tagBV *bv = line < (unsigned)(size_t)sym->field_24 ? sym->def_bv
                                          : ((tagSYM *)(size_t)t->field_24)->def_bv;
        if (bv)
            SbvOr(a, bv);
        return;
    }

    if (kind == 0xa) {
        tagSBVNEXTPOS pos;
        unsigned long def = SbvNextEx((tagBV *)(size_t)t->field_24, &pos);
        while (def != (unsigned long)-1) {
            // The original indexes a thread-local table of 0x64-byte records here.
            tagSYM *sym = (tagSYM *)(size_t)(def * 0x64);
            if (sym && sym->def_bv)
                SbvOr(a, sym->def_bv);
            def = SbvNextEx(0, &pos);
        }
        if (idx >= 2) {
            for (; idx; --idx) {
                SbvClrBit(a, idx);
                SbvSetBit(b, idx);
            }
        }
        return;
    }

    if (kind == 6 || kind == KIND_PAS) {
        tagPAS *pas = ItfGetPas((unsigned long)(kind == 6 ? t->field_28 : t->field_24));
        for (TagPasNode *node = (TagPasNode *)pas; node; node = node->next) {
            tagSYM *norm = OptDbg::CDbgInfoGenerator::GetNormalizedSym(node->sym);
            if (!norm || norm->field_48 == 0)
                continue;
            if (norm->def_bv)
                SbvOr(a, norm->def_bv);
            tagSYM *chain = norm->field_44;
            if (chain && chain->field_3c)
                SbvOr(a, chain->field_3c);
            ++idx;
        }
        return;
    }

    tagSYM *sym = (tagSYM *)(size_t)((SymInfo28 *)(size_t)t->field_24)->field_c;
    if (sym && sym->def_bv)
        SbvOr(a, sym->def_bv);
    tagSYM *chain = sym ? sym->field_44 : 0;
    if (chain && chain->field_3c)
        SbvOr(a, chain->field_3c);
}

// @ 0x101e1a40 open other: the original rotates the PAS walk with a saved outer node and keeps two stack slots; this build uses ordinary loops and a different register allocation
void ReachingName::ReachingNameAnalyzer::RecordOneGenKill(tagBLOCK *block, Tuple *a, Tuple *b)
{
    unsigned idx = (unsigned)(size_t)b->prev;   // +0x18 doubles as the definition index
    if (idx) {
        tagBV *gen = BvAllocPbv((tagMEMPOOL)9);
        gen->pool_kind = 9;
        tagBV *kill = BvAllocPbv((tagMEMPOOL)9);
        kill->pool_kind = 9;
        GetGenKillSet(kill, gen, b);
        SbvMinus(block->bv_2c, gen);
        SbvOr(block->bv_34, gen);
        SbvOr(block->bv_2c, kill);
        SbvFree(gen);
        SbvFree(kill);
    }
    if (idx < 2)
        return;
    unsigned char kind = b->kind;
    if (kind != 6 && kind != KIND_PAS) {
        tagSYM *sym = OptDbg::CDbgInfoGenerator::GetNormalizedSym(b);
        RecordOneGen(a, b, sym, idx);
        return;
    }
    tagPAS *pas = ItfGetPas((unsigned long)(kind == 6 ? b->field_28 : b->field_24));
    TagPasNode *outer = 0;
    for (TagPasNode *node = (TagPasNode *)pas; node; ) {
        tagSYM *sym = node->sym;
        if (sym->field_8 == 0xc) {
            outer = node;
            node = (TagPasNode *)sym->def_bv;
            if (!node)
                node = outer->next;
            continue;
        }
        tagSYM *norm = OptDbg::CDbgInfoGenerator::GetNormalizedSym(sym);
        if (norm && norm->field_48 != 0)
            RecordOneGen(a, b, norm, idx);
        ++idx;
        node = node->next;
    }
}

// @ 0x101e0ee0 open other: the original keeps the state bit-vectors in nine registers and rotates the block loop; this build uses locals and ordinary loops
void ReachingName::ReachingNameAnalyzer::CollectDefRanges()
{
    GetMustOwnership();
    tagBV *entry = BvAllocPbv((tagMEMPOOL)9);
    entry->pool_kind = 9;
    tagBV *gen = BvAllocPbv((tagMEMPOOL)9);
    gen->pool_kind = 9;
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool_kind = 9;
    unsigned pos = 2;
    for (; pos < count; ++pos)
        SbvSetBit(entry, pos);
    NamingStateGen(entry, field_24->blocks->head->tuples, 0, 0);
    for (tagBLOCK *block = field_24->blocks->head; block; block = block->next) {
        for (Tuple *t = block->tuples; t != block->tuples_end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            tagBV *bv = (tagBV *)(size_t)t->field_2c;
            tagSYM *sym = (tagSYM *)(size_t)t->field_24;
            tagSYM *norm = sym ? OptDbg::CDbgInfoGenerator::GetNormalizedSym(sym) : 0;
            if (norm) {
                if (norm->def_bv)
                    SbvOr(gen, norm->def_bv);
                for (TagPasNode *node = (TagPasNode *)ItfGetPas((unsigned long)t->field_28);
                     node; node = node->next) {
                    GetGenKillSet(tmp, gen, t);
                    NamingStateUpdate(block->bv_2c, bv, t, pos, gen);
                }
            }
            SbvFreeList(gen);
            SbvFreeList(tmp);
        }
    }
    SbvFree(entry);
    SbvFree(gen);
    SbvFree(tmp);
}

// @ 0x101e19e0 forced swap 20; swap 22; swap 28
void ReachingName::ReachingNameAnalyzer::RecordOneGen(Tuple *a, Tuple *b, tagSYM *sym, unsigned idx)
{
    ReachingNamingDefInfo *base = defs;
    unsigned i = idx;
    base[i].field_4 = b;
    defs[idx].field_0 = sym;
    defs[idx].field_8 = a;
    if (MscIsTupCopy(a, (int)base)) {
        if (a->dst->kind == 1 && a->src->kind == 2 && a->src->field_24 == (int)sym)
            defs[idx].field_d = 1;
    }
}

// @ 0x101e16c0 open frame: original reserves 12 bytes of locals with sub esp,0xc and sets changed=0 after loading field_24; this build uses two push ecx and sets it earlier, plus reloads ecx for the first SbvCopy
void ReachingName::ReachingNameAnalyzer::GetMustOwnership()
{
    tagBLOCK *block = field_24->blocks->head;
    while (block) {
        block->bv_30 = MustOwnershipGenSet(block->bv_2c);
        block->bv_48 = MustOwnershipGenSet(block->bv_38);
        block->bv_4c = MustOwnershipGenSet(block->bv_3c);
        block->bv_34 = MustOwnershipGenSet(block->bv_34);
        block = block->next;
    }
    tagBV *tmp;
    int changed;
    tagFUNC *func;
    do {
        tmp = BvAllocPbv((tagMEMPOOL)9);
        tmp->pool_kind = 9;
        func = field_24;
        changed = 0;
        block = func->blocks->head;
        if (block)
            SbvFreeList(tmp);
        while (block) {
            ReachingEdge *edge = block->field_8;
            if (edge) {
                SbvCopy(tmp, edge->target->bv_4c);
                for (edge = edge->next; edge; edge = edge->next)
                    SbvAnd(tmp, edge->target->bv_4c);
            }
            if (!SbvCmp(tmp, block->bv_48)) {
                SbvCopy(block->bv_48, tmp);
                SbvUnionMinus(block->bv_4c, tmp, block->bv_34, block->bv_30);
                changed = 1;
            }
            block = block->next;
        }
    } while (changed == 1);
    SbvFree(tmp);
}

// @ 0x101e1470 open regalloc: original keeps this in esi and p in edi with a dummy push ecx stack slot; this build keeps this in edi and p in esi with ebx as the outer loop iterator, costing 6 bytes
unsigned ReachingName::ReachingNameAnalyzer::EnumerateRegisterAndNamedDefinitions()
{
    count = 2;
    Tuple *p = (Tuple *)Tuple::FindNext(field_24->blocks->head->tuples, 0x17)->field_2c;
    while (p) {
        count = EnumerateOneDefinition(p, count);
        dbg->AddDefRangeForParamAtEntry(p);
        p = p->next;
    }
    unsigned result = count;
    for (Tuple *t = field_24->blocks->head->tuples; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            p = t->dst;
            while (p) {
                result = EnumerateOneDefinition(p, result);
                p = p->next;
            }
        }
    }
    return result;
}
