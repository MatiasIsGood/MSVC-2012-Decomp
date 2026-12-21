// build: /O2
// Begin available ranges for registers left after removing conflicts.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

struct tagSYM {
    char field_0[0x20];
    unsigned index;
};

typedef unsigned __int64 BitWord;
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
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
extern const BitWord BIT_clear_masks[];
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvMinus(tagBV *, tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

// The lazily initialised pointer to the physical-register overlap bit vectors.
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
public:
    rwlock *m_lock;                                 // 0x0
    bool locked;                                    // 0x4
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

static __forceinline tagBV **overlaps()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(global_symtab_lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = InitNColPhsyregOverlapsBvs::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

static __forceinline void subtractOverlaps(tagBV *set, tagBV *mask)
{
    tagSBV *a = set->head, *b = mask->head;
    while (a && b) {
        if (a->firstBit < b->firstBit) {
            a = a->next;
        } else if (a->firstBit > b->firstBit) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *empty = a;
                a = a->next;
                SbvFreeNode(set, empty);
            } else {
                a = a->next;
            }
        }
    }
}

// Continuation of SbvNextEx, with the cursor held locally across pool calls.
static __forceinline unsigned long nextReg(tagSBVNEXTPOS &pos)
{
    if (!pos.remaining) {
        if (!pos.node)
            return ~0UL;
        pos.node = pos.node->next;
        if (!pos.node)
            return ~0UL;
        pos.remaining = pos.node->bits;
    }
    unsigned long word = (unsigned long)pos.remaining;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        base = 32;
        word = (unsigned long)(pos.remaining >> 32);
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base + pos.node->firstBit;
    pos.remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

extern "C" void *__cdecl memset(void *, int, unsigned);

struct pool {
    pool *next;
    unsigned size;
};
class MEMALLO {
public:
    static pool *GetPool();
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};

struct AllocatorTls {
    char pad_0[0xa8];
    pool *pools;
    char *cursor;
    unsigned remaining;
    char *spare;
    unsigned spareRemaining;
    char pad_bc[0xf658 - 0xbc];
    tagNCOLTUPRGN **available;
};
__declspec(thread) AllocatorTls tls_0;

// A pool has an eight-byte header. Fresh space is cleared once, so a new
// range already has null links and zero endpoints when the caller takes it.
static __forceinline tagNCOLTUPRGN *newRange()
{
    const unsigned bytes = sizeof(tagNCOLTUPRGN);
    unsigned space = tls_0.spareRemaining;
    if (space >= bytes) {
        char *p = tls_0.spare;
        tls_0.spare += bytes;
        tls_0.spareRemaining = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    space = tls_0.remaining;
    if (space >= bytes) {
        char *p = tls_0.cursor;
        tls_0.cursor += bytes;
        tls_0.remaining = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (tls_0.remaining > 4096 - sizeof(pool) - bytes) {
        page->next = tls_0.pools->next;
        tls_0.pools->next = page;
        tls_0.spareRemaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.spare = p + bytes;
    } else {
        page->next = tls_0.pools;
        tls_0.pools = page;
        tls_0.spare = tls_0.cursor;
        tls_0.spareRemaining = tls_0.remaining;
        tls_0.cursor = p;
        tls_0.remaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.cursor += bytes;
    }
    return (tagNCOLTUPRGN *)p;
}

// @ 0x10108870 open 84% frame: align on restores the 0x2c frame but the first vector stays in esi instead of ebx and lock setup remains inline
void NColStartAvailability(tagBV *available, tagBV *excluded, Tuple *t, unsigned end)
{
    tagSBVNEXTPOS skip;
    for (unsigned long i = SbvNextEx(excluded, &skip); i != ~0UL; i = SbvNextEx(0, &skip)) {
        tagBV **table = NColPhysregOverlapsBvs;
        SbvMinus(available, table[i]);
    }
    if (t) {
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind != KIND_REG)
                continue;
            tagSYM *reg = src->reg;
            if (reg) {
                tagBV **table = overlaps();
                subtractOverlaps(available, table[reg->index]);
            }
        }
    }
    tagSBVNEXTPOS cursor;
    unsigned long reg = SbvNextEx(available, &cursor);
    for (; reg != ~0UL; reg = nextReg(cursor)) {
        tagNCOLTUPRGN *range = newRange();
        range->end = end;
        range->next = tls_0.available[reg];
        range->next->prev = range;
        tls_0.available[reg] = range;
    }
}
