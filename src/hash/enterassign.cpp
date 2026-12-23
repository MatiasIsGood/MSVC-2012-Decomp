// build: ltcg /O2 /Oy-
// Value numbering of an assignment: find the hash entry of (ASSIGN, type, destination, source), or make one with a new
// hash symbol, and record what invalidates it: the symbols' kill lists and the sparse bit vectors built from them.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

#include "valuehash.h"

typedef unsigned __int64 BitWord;
extern const BitWord BIT_clear_masks[];

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
union ScanWord {
    BitWord bits;
    struct { unsigned long low, high; } halves;
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

// SbvAlloc as inlined: a refill reserves ten nodes and returns the first.
__forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = State()->pools.first[pool];
    if (node) {
        State()->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        State()->pools.first[pool] = item;
        while (item < node + 9) {
            item->next = item + 1;
            ++item;
        }
        State()->pools.last[pool] = node + 9;
        node[9].next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// The original inlines the allocator at some of these places and calls it at others.
template <bool Inline> __forceinline tagSBV *NewNode(tagBV *bv)
{
    return Inline ? allocateNode(bv) : SbvAlloc(bv);
}

template <bool Inline> __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = NewNode<Inline>(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

template <bool Inline> __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode<Inline>(bv, bit)->bits |= BIT_masks[bit & 63];
}

template <bool Inline> __forceinline tagSBV *AppendNode(tagBV *bv, tagSBV *prev)
{
    if (!Inline)
        return SbvAddNode(bv, prev);
    tagSBV *node = allocateNode(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// SbvCopy: reuse the old nodes, then grow; what is left over goes back to the pool.
template <bool Inline> __forceinline void CopyVector(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = AppendNode<Inline>(dst, prev);
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

// SbvOr: merge the sorted words.
template <bool Inline> __forceinline void OrVector(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    if (!dst->head) {
        CopyVector<Inline>(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        unsigned long current = p->firstBit;
        if (current >= base) {
            if (current > base) {
                tagSBV *node = NewNode<Inline>(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (s) {
        tagSBV *node = NewNode<Inline>(dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

// SbvFreeList: splice the whole chain into the pool's free list.
__forceinline void ClearVector(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (State()->pools.first[pool])
            State()->pools.last[pool]->next = bv->head;
        else
            State()->pools.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                State()->pools.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// SbvNextEx(0, pos), inlined.
__forceinline unsigned long ScanNext(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    ScanWord bits;
    bits.bits = pos->remaining;
    unsigned long high = bits.halves.high;
    unsigned long low = bits.halves.low;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = high;
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + (bit + base);
    ScanWord keep;
    keep.bits = BIT_clear_masks[index & 63];
    bits.halves.low = keep.halves.low & low;
    bits.halves.high = keep.halves.high & high;
    pos->remaining = bits.bits;
    return index;
}

// HshRebuildAllAliasIndirKillVector (0x10139940), inlined.
__forceinline void RebuildIndirKillVector()
{
    if (State()->indirKills) {
        ClearVector(State()->indirKills);
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(State()->indirSymbols[0], &pos); i != ~0UL; i = ScanNext(&pos))
            OrVector<true>(State()->indirKills, State()->killVectors[i]);
        for (unsigned long j = SbvNextEx(State()->indirSymbols[1], &pos); j != ~0UL; j = ScanNext(&pos))
            OrVector<false>(State()->indirKills, State()->killVectors[j]);
    }
}

__forceinline tagBV *NewVector()
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)12);
    bv->pool = 12;
    return bv;
}

// HshAddToKillList with HshInsertKill inlined: writing sym kills kill's entry. First says which of the two places
// this is: the original inlines the bit setting differently in each.
template <bool First> __forceinline void AddToKillList(tagSYM *sym, tagSYM *kill)
{
    for (KillNode *n = sym->kills; n; n = n->next)
        if (n->sym == kill)
            return;

    KillNode *node = (KillNode *)getmem(12, sizeof(KillNode));
    node->sym = kill;
    node->next = sym->kills;
    sym->kills = node;
    node->owner = sym;
    node->nextKiller = kill->killedBy;
    kill->killedBy = node;

    if (!kill->killVector) {
        tagBV *bv = NewVector();
        kill->killVector = bv;
        SetBit<First>(bv, kill->id);
    }
    if (!sym->killVector) {
        tagBV *bv = NewVector();
        sym->killVector = bv;
        if (First)
            SbvSetBit(bv, sym->id);
        else
            SetBit<false>(bv, sym->id);
    }
    HshUpdateKillVectors(kill);
    if (!State()->field_eab0)
        RebuildIndirKillVector();
}

template <bool Inline> __forceinline void AddDependent(tagSYM *sym, tagSYM *entry)
{
    if (!sym->dependents)
        sym->dependents = NewVector();
    SetBit<Inline>(sym->dependents, entry->id);
}

// A constant copied whole: the original loads both halves to use the low byte.
struct ValueBytes {
    unsigned char low;
    unsigned char rest[7];
};
__forceinline unsigned LeafValue(Tuple *t)
{
    if (!t)
        return 0;
    switch (t->kind) {
    case 1:
    case 2:
    case 3:
        return t->sym->id;
    case 4:
        return t->sym->offset;
    case 5:
    case 6:
        return t->sym->id;
    case 7:
    {
        ValueBytes value = *(const ValueBytes *)&t->value;
        return value.low;
    }
    case 8:
        return (unsigned)t->sym;
    default:
        __assume(0);
    }
}

// HshGetKey, inlined.
__forceinline unsigned KeySlot(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->sources[i]; ++i)
        sum += LeafValue(State()->sources[i]);
    return sum % 101;
}

__forceinline unsigned char BitCount(unsigned value)
{
    unsigned char count = 0;
    while (value) {
        ++count;
        value >>= 1;
    }
    return count;
}

// Whether the kind of t is in the set, as the mask that is left of it.
__forceinline unsigned KindIn(Tuple *t, unsigned kinds)
{
    unsigned mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// An operand kept in a hash entry: a leaf already held by one is copied first.
__forceinline Tuple *KeepOperand(Tuple *t)
{
    if (KindIn(t, 0xffe)) {
        if (t->operandFlags & 0x40)
            t = Tuple::Copy(t, (tagMEMPOOL)0);
        t->operandFlags |= 0x40;
    }
    return t;
}

// The symbol of a register or symbol, or of a memory operand.
__forceinline tagSYM *SourceSym(Tuple *t)
{
    if (KindIn(t, 6))
        return t->sym;
    if (KindIn(t, 0x60))
        return t->sym;
    return 0;
}

// @ 0x100d8d20 open 92% frame: the original aligns esp and reserves 0x54 bytes, ours reserves 0x40. With frame align on ours reserves 0x44. All four SbvFreeNode calls lie in a separate cold piece in the original.
tagSYM *HshEnterAssign(Tuple *t, unsigned char recordCopy)
{
    Tuple *target = t->dst;
    TupleType type = t->type;
    Tuple *source = t->src;
    HshMakeSrcList(2, target, source);
    unsigned slot = KeySlot(0x510, type);
    tagSYM *result;
    tagHASHENTRY *entry = HshFindEntry(slot, 0x510, type);
    if (entry) {
        result = entry->sym;
    } else {
        entry = (tagHASHENTRY *)getmem(13, sizeof(tagHASHENTRY));
        result = SymAlloc(15);
        result->type = type;
        unsigned size = type.bits & 0xfff;
        result->size = size;
        result->kind = 3;
        result->base = result;

        unsigned char bits = (type.Size() ? BitCount((size * 2 - 1) >> 1) : BitCount(4)) + 1;
        if (type.BaseType() == 6 || type.BaseType() == 7) {
            if (((__int64)1 << (unsigned char)(bits - 1)) > 8)
                bits = BitCount(4) + 1;
        }
        result->sizeBits = bits;
        SetBit<false>(State()->hashSymbols, result->id);
        entry->sym = result;
        result->entry = entry;
        entry->opcode = 0x510;
        entry->type = type;

        Tuple *operands = KeepOperand(State()->sources[0]);
        Tuple *last = operands;
        for (int i = 1; State()->sources[i]; ++i) {
            Tuple *operand = KeepOperand(State()->sources[i]);
            last->next = operand;
            last = operand;
        }
        entry->src = operands;

        entry->next = State()->buckets[slot];
        State()->buckets[slot] = entry;
        ++State()->entries;
        entry->src->operandFlags &= ~0x2000;
        entry->src->operandFlags &= ~0x100;

        tagSYM *entrySym = entry->sym;
        tagSYM *sourceSym = SourceSym(source);
        tagSYM *targetSym = target->sym;
        if (sourceSym) {
            AddToKillList<true>(sourceSym, entrySym);
            AddDependent<false>(sourceSym, entrySym);
            if (sourceSym->kind == 3)
                SbvSetBit(State()->hashCopies, entrySym->id);
        }
        SetBit<false>(State()->assignments, entrySym->id);
        AddToKillList<false>(targetSym, entrySym);
        AddDependent<true>(targetSym, entrySym);
        if (recordCopy && sourceSym != targetSym) {
            AssignNode *node = (AssignNode *)getmem(12, sizeof(AssignNode));
            node->sym = entrySym;
            node->next = targetSym->assigns;
            targetSym->assigns = node;
        }
        result = entrySym;
    }
    t->valueSym = result;
    if (t->flags & 0x20)
        result->flags |= 0x100;
    return result;
}
