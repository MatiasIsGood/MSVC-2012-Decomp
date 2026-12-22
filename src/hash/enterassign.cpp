// build: /O2
// Value numbering of an assignment: find the hash entry of (ASSIGN, type, destination, source), or make one with a new
// hash symbol, and record what invalidates it: the symbols' kill lists and the sparse bit vectors built from them.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
enum tagMEMPOOL : int;
char *getmem(unsigned pool, unsigned bytes);
struct tagSYM;

// The sparse bit vectors and their free lists, as in src/bitvect/storage.h.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};
extern __declspec(thread) VectorPools tls_450;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// Only the fields and calls used here (include/tuple.h declares Copy with another pool type).
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned short field_e;
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    int field_20;
    union { tagSYM *sym; int number; };
    __int64 value;              // field_28; its high half, field_2c, is an instruction's value symbol
    Tuple *src;
    Tuple *dst;

    tagSYM *&ValueSym() { return *((tagSYM **)&value + 1); }
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct KillNode {
    KillNode *next;             // in the list of the symbol written
    KillNode *nextKiller;       // in the list of the entry it kills
    tagSYM *sym;                // the entry's symbol
    tagSYM *owner;
};
struct AssignNode {
    AssignNode *next;
    tagSYM *sym;
};
struct tagHASHENTRY {
    tagHASHENTRY *next;
    unsigned long opcode;
    TupleType type;
    Tuple *operands;
    tagSYM *sym;
};
struct tagSYM {
    TupleType type;             // 0x00
    int field_4;
    unsigned char kind;         // 0x08: 3, a hash variable
    char field_9[3];
    tagSYM *field_c;
    int field_10[3];
    tagHASHENTRY *entry;        // 0x1c
    unsigned long id;           // 0x20
    unsigned size;              // 0x24
    int regNumber;              // 0x28
    int field_2c;
    unsigned char sizeBits;     // 0x30
    char field_31[9];
    unsigned short flags;       // 0x3a
    KillNode *kills;            // 0x3c: entries that writing this symbol kills
    KillNode *killedBy;         // 0x40
    AssignNode *assigns;        // 0x44
    tagBV *killVector;          // 0x48
    tagBV *dependents;          // 0x4c
};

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

extern __declspec(thread) Tuple *tls_e2b4[0x200];       // the source operands of the key being made
extern __declspec(thread) tagHASHENTRY *tls_e0f0[];     // the hash buckets
extern __declspec(thread) int tls_e284;                 // entries made
extern __declspec(thread) tagBV **tls_e298;             // the kill vector of each symbol, by number
extern __declspec(thread) tagBV *tls_e2a4;              // everything an indirect store kills
extern __declspec(thread) tagBV *tls_e2a8;              // all assignment entries
extern __declspec(thread) tagBV *tls_e2ac;              // those whose source is a hash variable
extern __declspec(thread) tagBV *tls_e2b0;              // all hash variables
extern __declspec(thread) int tls_eab8;
extern __declspec(thread) tagBV *tls_ebfc, *tls_ec00;   // the symbols that make up tls_e2a4

void __cdecl HshMakeSrcList(unsigned count, ...);
tagHASHENTRY *HshFindEntry(unsigned slot, unsigned long opcode, TupleType type);
tagSYM *SymAlloc(unsigned char kind);
void HshUpdateKillVectors(tagSYM *sym);
tagBV *BvAllocPbv(tagMEMPOOL pool);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSBV *SbvAlloc(tagBV *bv);
tagSBV *SbvAddNode(tagBV *bv, tagSBV *prev);
void SbvFreeNode(tagBV *bv, tagSBV *node);
void SbvSetBit(tagBV *bv, unsigned long bit);

// SbvAlloc as inlined: a refill reserves ten nodes and returns the first.
__forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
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
    if (!dst->head) {
        CopyVector<Inline>(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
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
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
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
    if (tls_e2a4) {
        ClearVector(tls_e2a4);
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(tls_ebfc, &pos); i != ~0UL; i = ScanNext(&pos))
            OrVector<true>(tls_e2a4, tls_e298[i]);
        for (unsigned long j = SbvNextEx(tls_ec00, &pos); j != ~0UL; j = ScanNext(&pos))
            OrVector<false>(tls_e2a4, tls_e298[j]);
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
    if (!tls_eab8)
        RebuildIndirKillVector();
}

template <bool Inline> __forceinline void AddDependent(tagSYM *sym, tagSYM *entry)
{
    if (!sym->dependents)
        sym->dependents = NewVector();
    SetBit<Inline>(sym->dependents, entry->id);
}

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
        return t->sym->regNumber;
    case 5:
    case 6:
        return t->sym->id;
    case 7:
        return (unsigned char)t->value;
    case 8:
        return t->number;
    default:
        __assume(0);
    }
}

// HshGetKey, inlined.
__forceinline unsigned KeySlot(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + type.Size();
    for (int i = 0; tls_e2b4[i]; ++i)
        sum += LeafValue(tls_e2b4[i]);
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

// An operand kept in a hash entry: a leaf already held by one is copied first.
__forceinline Tuple *KeepOperand(Tuple *t)
{
    if ((1 << t->kind) & 0xffe) {
        if (t->operandFlags & 0x40)
            t = Tuple::Copy(t, (tagMEMPOOL)0);
        t->operandFlags |= 0x40;
    }
    return t;
}

__forceinline tagSYM *SourceSym(Tuple *t)
{
    unsigned mask = 1 << t->kind;
    if (mask & 6)
        return t->sym;
    if (mask & 0x60)
        return t->sym;
    return 0;
}

// @ 0x100d8d20 open 83% layout: the original puts its rare blocks out of line by the recorded profile (about 90 more jumps and aligned loops), keeps the leaf-value switch as a jump table with kind 2 tested first, and has an 8-byte aligned frame; which allocator and bit-set calls are inlined is copied from the original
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
        result->size = type.Size();
        result->kind = 3;
        result->field_c = result;

        unsigned char bits = BitCount(type.Size() ? (type.Size() * 2 - 1) >> 1 : 4) + 1;
        if (type.BaseType() == 6 || type.BaseType() == 7) {
            if (((__int64)1 << (unsigned char)(bits - 1)) > 8)
                bits = BitCount(4) + 1;
        }
        result->sizeBits = bits;
        SetBit<false>(tls_e2b0, result->id);
        entry->sym = result;
        result->entry = entry;
        entry->opcode = 0x510;
        entry->type = type;

        Tuple *operands = KeepOperand(tls_e2b4[0]);
        Tuple *last = operands;
        for (int i = 1; tls_e2b4[i]; ++i) {
            Tuple *operand = KeepOperand(tls_e2b4[i]);
            last->next = operand;
            last = operand;
        }
        entry->operands = operands;

        entry->next = tls_e0f0[slot];
        tls_e0f0[slot] = entry;
        ++tls_e284;
        entry->operands->operandFlags &= ~0x2000;
        entry->operands->operandFlags &= ~0x100;

        tagSYM *entrySym = entry->sym;
        tagSYM *sourceSym = SourceSym(source);
        tagSYM *targetSym = target->sym;
        if (sourceSym) {
            AddToKillList<true>(sourceSym, entrySym);
            AddDependent<false>(sourceSym, entrySym);
            if (sourceSym->kind == 3)
                SbvSetBit(tls_e2ac, entrySym->id);
        }
        SetBit<false>(tls_e2a8, entrySym->id);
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
    t->ValueSym() = result;
    if (t->flags & 0x20)
        result->flags |= 0x100;
    return result;
}
