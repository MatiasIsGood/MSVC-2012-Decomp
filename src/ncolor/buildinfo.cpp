// build: /O2 /Oy
// The reverse sweep of the new allocator. Candidate bits 0..lastCandidate
// and offset physical-register bits share a live set until each block's
// input and output sets are split.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
extern const unsigned long RegAttrib[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind, flags;
    tagSYM *root;
    char field_10[0x10];
    unsigned regnum;
    char field_24[0x14];
    unsigned index;
    char field_3c[0x28];
};
struct Edge {
    Edge *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char field_0[0xc];
    Edge *outgoing;
    char field_10[0x10];
    Tuple *last;
    char field_24[0x94];
    unsigned number;
};
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    Blocks *blocks;
};
struct BlockData {
    tagBV *in, *out, *physIn, *physOut;
    tagBV *liveIn, *liveOut, *kill, *gen, *defs;
    char field_24[0x10];
};
struct Range {
    Range *next, *prev;
    unsigned first, last;
};
struct Position {
    Position *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char field_0[0x10];
    Range *ranges;
    Position *defs, *uses, *references;
    char field_20[0x18];
    tagSYM *preferred;
    int field_3c;
    unsigned first, last;
    char field_48[8];
    unsigned operandFlags, preferredAt;
    int field_58;
};
struct Physical {
    tagSYM *reg;
    unsigned first, last;
};
struct Availability {
    int field_0, field_4;
    unsigned last;
};
struct PoolState {
    char field_8[0x450 - 8];
    tagSBV *first[47], *last[47];
    tagBV *vectors[47];
};
struct BuildState {
    char field_0[8];
    PoolState pools;
    char field_684[0xf640 - 0x684];
    tagNCOLLIFETIME *lifetimes;
    Physical *physical;
    BlockData *data;
    tagBLOCK **blocks;
    char field_f650[8];
    Availability **availability;
    char field_f65c[0xf698 - 0xf65c];
    int maxPressure;
    int *pressure;
    char field_f6a0[0x113f4 - 0xf6a0];
    tagSYM *registers;
};
extern __declspec(thread) BuildState tls_0;

enum tagMEMPOOL { AnalysisPool = 8 };
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvSetAll(tagBV *, unsigned long);
unsigned long SbvCount(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);

void NColInitializeAvailability(unsigned);
void NColCreateAvailabilityBlockMaps(unsigned);
void NColStartAvailability(tagBV *, tagBV *, Tuple *, unsigned);
void NColTerminateAvailability(tagBV *, unsigned);
int NColMdIsCopyInstr(Tuple *);
int NColSymHasPrecedingDefInSameBlock(tagSYM *, Tuple *);

// As in singletonptr.cpp, some accesses inline the lazy initialization.
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
public:
    rwlock *m_lock;
    bool locked;
    AutoWriteLock(rwlock *, char *, int);
};
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};
template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

static __forceinline tagBV **Overlaps()
{
    if (!NColPhysregOverlapsBvs.value) {
        // The three lock objects all have 8-byte aligned stack slots.
        __declspec(align(8)) AutoWriteLock lock(global_symtab_lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = InitNColPhsyregOverlapsBvs::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(AnalysisPool);
    set->pool = AnalysisPool;
    return set;
}

static __forceinline void ReturnNodes(tagBV *set)
{
    if (set->head) {
        int pool = set->pool;
        if (tls_0.pools.first[pool])
            tls_0.pools.last[pool]->next = set->head;
        else
            tls_0.pools.first[pool] = set->head;
        for (tagSBV *p = set->head; p; p = p->next) {
            if (!p->next) {
                tls_0.pools.last[pool] = p;
                break;
            }
        }
        set->head = 0;
    }
}

static __forceinline void ReturnSet(tagBV *set, bool inlineNodes)
{
    if (set) {
        if (inlineNodes)
            ReturnNodes(set);
        else
            SbvFreeList(set);
        tagBV *&freeList = tls_0.pools.vectors[set->pool];
        set->nextFree = freeList;
        freeList = set;
    }
}

static __forceinline tagSBV *NewNode(tagBV *set)
{
    int pool = set->pool;
    tagSBV *node = tls_0.pools.first[pool];
    if (node) {
        tls_0.pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->bits = 0;
    node->next = 0;
    return node;
}

static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **link = &set->head;
    tagSBV *p = set->head;
    tagSBV *q = other->head;
    while (p && q) {
        if (p->firstBit >= q->firstBit) {
            if (p->firstBit > q->firstBit) {
                tagSBV *node = SbvAlloc(set);
                node->next = p;
                node->firstBit = q->firstBit;
                *link = p = node;
            }
            p->bits |= q->bits;
            q = q->next;
        }
        link = &p->next;
        p = *link;
    }
    while (q) {
        tagSBV *node = NewNode(set);
        node->firstBit = q->firstBit;
        node->bits = q->bits;
        *link = node;
        link = &node->next;
        q = q->next;
    }
}

static __forceinline tagSBV *LowerBound(tagBV *set, unsigned first)
{
    tagSBV *node = set->head;
    while (node && node->firstBit < first)
        node = node->next;
    return node;
}

static __forceinline bool IsSet(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV *node = LowerBound(set, first);
    return node && node->firstBit == first && (node->bits & BIT_masks[bit & 63]);
}

static __forceinline void RemoveBit(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV *node = LowerBound(set, first);
    if (node && node->firstBit == first) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(set, node);
    }
}

static __forceinline void AddBit(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(set);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

// The hot loops inline the continuation of SbvNextEx.
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base = 0;
    if (!word) {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base;
    bit += pos->node->firstBit;
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

static __forceinline void OpenRange(tagNCOLLIFETIME *life, unsigned position)
{
    Range *range = (Range *)getmem(AnalysisPool, sizeof(Range));
    range->first = range->last = position;
    if (life->ranges) {
        range->next = life->ranges;
        life->ranges->prev = range;
    }
    life->ranges = range;
}

static __forceinline void Record(Position *&list, unsigned position)
{
    Position *entry = (Position *)getmem(AnalysisPool, sizeof(Position));
    entry->position = position;
    entry->next = list;
    list = entry;
}

static __forceinline void RecordReference(tagNCOLLIFETIME *life, unsigned position, bool isDef)
{
    if (!life->last)
        life->last = position;
    life->first = position;
    if (isDef)
        Record(life->defs, position);
    else
        Record(life->uses, position);
    Record(life->references, position);
}

static __forceinline bool TrackRegister(unsigned reg)
{
    return reg < 0x161 && (reg < 0x53 || reg > 0x57);
}

static __forceinline void Terminate(tagBV *set, unsigned position)
{
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(set, &pos); bit != ~0UL; bit = NextBit(&pos)) {
        Availability *avail = tls_0.availability[bit];
        if (!avail->last)
            avail->last = position;
    }
}

static __forceinline tagBV *SplitPhysical(tagBV *set, tagBV *scratch, tagBV *candidateBits, unsigned lastCandidate)
{
    SbvCopy(scratch, set);
    SbvAnd(set, candidateBits);
    SbvMinus(scratch, set);
    tagBV *result = NewSet();
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(scratch, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
        tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
        SbvSetBit(result, reg->regnum);
    }
    return result;
}

// Along a real edge only changed live bits matter. Across a gap the
// caller has already split the candidate ranges, so only reconcile
// physical bits in the differences.
static __forceinline void Reconcile(tagBV *out, tagBV *live, tagBV *scratch, tagBV *candidateBits,
                                    tagBV *changed, tagBV *busy, unsigned position,
                                    unsigned lastCandidate, bool connected)
{
    if (!SbvCmp(out, live)) {
        SbvCopy(scratch, out);
        if (!connected)
            SbvMinus(scratch, candidateBits);
        SbvMinus(scratch, live);
        tagSBVNEXTPOS entering;
        for (unsigned long bit = SbvNextEx(scratch, &entering); bit != ~0UL; bit = SbvNextEx(0, &entering)) {
            if (connected && bit <= lastCandidate) {
                OpenRange(tls_0.lifetimes + bit, position - 1);
            } else {
                tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
                NColTerminateAvailability(NColPhysregOverlapsBvs[reg->regnum], position);
                SbvSetBit(busy, reg->regnum);
            }
        }
        SbvCopy(scratch, live);
        if (!connected)
            SbvMinus(scratch, candidateBits);
        SbvMinus(scratch, out);
        tagSBVNEXTPOS leaving;
        for (unsigned long bit = SbvNextEx(scratch, &leaving); bit != ~0UL; bit = SbvNextEx(0, &leaving)) {
            if (connected && bit <= lastCandidate) {
                tls_0.lifetimes[bit].ranges->first = position;
            } else {
                tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
                SbvOr(changed, NColPhysregOverlapsBvs[reg->regnum]);
                SbvClrBit(busy, reg->regnum);
            }
        }
    }
}

// @ 0x100d7220 open 89% frame: 232 bytes and two saved registers versus 228 and three, with physical-register transitions still in the hot piece
void NColBuildInfo(tagFUNC *func, unsigned position, unsigned lastCandidate)
{
    NColInitializeAvailability(position);
    unsigned block = func->blocks->last->number;
    tagBV *changed = NewSet();
    tagBV *live = NewSet();
    tagBV *busy = NewSet();
    tagBV *scratch = NewSet();
    tagBV *liveIn = NewSet();
    tagBV *candidateBits = NewSet();
    SbvSetAll(candidateBits, lastCandidate + 1);
    int pressure = 0;
    tls_0.maxPressure = 0;

    for (Tuple *t = func->blocks->last->last; t; t = t->prev, --position) {
        if (t->flags & TUPLE_IS_INSTR) {
            // Visit definitions before uses. A read-modify-write keeps its
            // incoming value live, as can a definition of part of a symbol.
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == KIND_REG) {
                    tagSYM *sym = dst->sym;
                    unsigned index = sym->root->index;
                    if (dst->reg) {
                        if (!TrackRegister(dst->reg->regnum))
                            continue;
                        unsigned root = dst->reg->root->regnum;
                        if (!(RegAttrib[root] & 2)) {
                            tls_0.registers[root].flags |= 0x10;
                            tls_0.registers[dst->reg->regnum].flags |= 0x10;
                        }
                        tagBV *overlaps;
                        if (sym->kind == 1) {
                            overlaps = NColPhysregOverlapsBvs[dst->reg->regnum];
                        } else {
                            tagSYM *reg = tls_0.physical[index].reg;
                            unsigned bit = lastCandidate + index;
                            if (Tuple::FindSrcSym(t, sym) || (sym->root != sym &&
                                (SbvTestBit(liveIn, bit) || NColSymHasPrecedingDefInSameBlock(sym, t))))
                                continue;
                            RemoveBit(live, bit);
                            RemoveBit(busy, reg->regnum);
                            overlaps = Overlaps()[reg->regnum];
                        }
                        SbvOr(changed, overlaps);
                    } else {
                        tagNCOLLIFETIME *life = tls_0.lifetimes + index;
                        if (life->operandFlags) {
                            unsigned &flags = t->src->operandFlags;
                            flags = (flags & ~0x1c00u) | ((life->operandFlags << 10) & 0x1c00);
                        }
                        if (!IsSet(live, index)) {
                            SbvSetBit(live, index);
                            OpenRange(life, position);
                        }
                        if (!Tuple::FindSrcSym(t, sym) && (sym->root == sym ||
                            (!SbvTestBit(liveIn, index) && !NColSymHasPrecedingDefInSameBlock(sym, t)))) {
                            RemoveBit(live, index);
                            if (NColMdIsCopyInstr(t) && t->src->kind == KIND_REG &&
                                t->src->reg && t->src->reg->kind == 1) {
                                life->preferred = t->src->reg->root;
                                life->preferredAt = position;
                            }
                        }
                        life->ranges->first = position;
                        RecordReference(life, position, true);
                    }
                } else if (dst->kind == 10) {
                    // Kind 10 carries a register mask in the symbol slot.
                    tagBV *mask = (tagBV *)dst->sym;
                    tagSBVNEXTPOS pos;
                    for (unsigned long bit = SbvNextEx(mask, &pos); bit != ~0UL; bit = NextBit(&pos)) {
                        if (!(RegAttrib[bit] & 2))
                            tls_0.registers[bit].flags |= 0x10;
                        if (TrackRegister(tls_0.registers[bit].regnum))
                            IncludeSet(changed, Overlaps()[bit]);
                    }
                }
            }
            if (changed->head) {
                Terminate(changed, position + 1);
                NColStartAvailability(changed, busy, t, position);
                ReturnNodes(changed);
            }

            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != KIND_REG)
                    continue;
                tagSYM *sym = src->sym->root;
                unsigned index = sym->index;
                if (src->reg) {
                    if (sym->kind == 1 || !TrackRegister(src->reg->regnum))
                        continue;
                    unsigned bit = lastCandidate + index;
                    if (!IsSet(live, bit)) {
                        AddBit(live, bit);
                        ++pressure;
                        tagSYM *reg = tls_0.physical[index].reg;
                        Terminate(Overlaps()[reg->regnum], position);
                        AddBit(busy, reg->regnum);
                    }
                } else {
                    tagNCOLLIFETIME *life = tls_0.lifetimes + index;
                    life->operandFlags = (src->operandFlags >> 10) & 7;
                    src->operandFlags &= ~0x1c00u;
                    src->ud_link = 0;
                    if (IsSet(live, sym->index)) {
                        life->ranges->first = position;
                    } else {
                        AddBit(live, sym->index);
                        ++pressure;
                        OpenRange(life, position);
                        if (NColMdIsCopyInstr(t) && t->dst->kind == KIND_REG &&
                            t->dst->reg && t->dst->reg->kind == 1) {
                            life->preferred = t->dst->reg->root;
                            life->preferredAt = position;
                        }
                    }
                    RecordReference(life, position, false);
                }
            }
            continue;
        }

        // In a block marker the register slot holds the block itself.
        if (t->kind != KIND_BLOCK || !t->reg || !block)
            continue;
        // Count each new source made live since the last boundary. A kill
        // removes its bit without decrementing this pressure counter.
        tls_0.pressure[block] = pressure;
        if (pressure > tls_0.maxPressure)
            tls_0.maxPressure = pressure;

        // The previous block can extend ranges through this marker only
        // if its successor list actually reaches the block we just scanned.
        --block;
        BlockData *data = tls_0.data + block;
        Edge *edge = tls_0.blocks[block]->outgoing;
        while (edge && edge->to != (tagBLOCK *)t->reg)
            edge = edge->nextOut;

        ReturnSet(data->kill, true);
        data->kill = 0;
        ReturnSet(data->gen, true);
        data->gen = 0;
        ReturnSet(data->defs, true);
        data->defs = 0;
        if (data->liveIn) {
            ReturnSet(data->liveIn, false);
            data->liveIn = 0;
            ReturnSet(data->liveOut, false);
            data->liveOut = 0;
        }
        SbvCopy(liveIn, data->in);
        tagBV *out = data->out;
        if (!edge) {
            // Break all candidate ranges across the gap, including common
            // bits. Physical availability only changes at differences.
            SbvCopy(scratch, live);
            SbvAnd(scratch, candidateBits);
            tagSBVNEXTPOS closing;
            for (unsigned long bit = SbvNextEx(scratch, &closing); bit != ~0UL; bit = SbvNextEx(0, &closing))
                tls_0.lifetimes[bit].ranges->first = position;

            SbvCopy(scratch, out);
            SbvAnd(scratch, candidateBits);
            tagSBVNEXTPOS opening;
            for (unsigned long bit = SbvNextEx(scratch, &opening); bit != ~0UL; bit = SbvNextEx(0, &opening))
                OpenRange(tls_0.lifetimes + bit, position - 1);
            Reconcile(out, live, scratch, candidateBits, changed, busy, position, lastCandidate, false);
        } else {
            Reconcile(out, live, scratch, candidateBits, changed, busy, position, lastCandidate, true);
        }
        if (changed->head) {
            NColStartAvailability(changed, busy, 0, position - 1);
            SbvFreeList(changed);
        }
        SbvCopy(live, out);
        pressure = SbvCount(live);
        data->physIn = SplitPhysical(data->in, scratch, candidateBits, lastCandidate);
        data->physOut = SplitPhysical(data->out, scratch, candidateBits, lastCandidate);
    }

    // The original returns five headers here, leaving busy in the analysis pool.
    SbvFree(changed);
    SbvFree(live);
    SbvFree(scratch);
    SbvFree(liveIn);
    SbvFree(candidateBits);
    NColCreateAvailabilityBlockMaps(func->blocks->last->number);
}
