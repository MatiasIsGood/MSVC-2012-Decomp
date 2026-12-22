// Expand the two sparse PAS type sets into byte tables.
#pragma pack(push, 4)
struct tagSBV {
    unsigned base;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];
char *__fastcall getmem(unsigned pool, unsigned size);

struct ThreadState {
    char pad_0[0xec04];
    tagBV *first;
    tagBV *second;
    unsigned char *firstTable;
    unsigned char *secondTable;
    char pad_ec14[0x34];
    unsigned count;
};
extern __declspec(thread) ThreadState tls_0;
void __fastcall SbvFree(tagBV *);

static __forceinline bool Find(tagBV *set, unsigned base, tagSBV **position)
{
    for (tagSBV *p = set->head; p; p = p->next) {
        if (p->base >= base) {
            *position = p;
            return p->base == base;
        }
    }
    *position = 0;
    return true;
}

static __forceinline bool Contains(tagBV *set, unsigned index)
{
    tagSBV *node;
    if (!Find(set, index & ~63u, &node) || !node)
        return false;
    unsigned bit = index & 63;
    return (BIT_masks[bit] & node->bits) != 0;
}

// @ 0x10052730 forced 0,1,2,3,4,18,5,6,8,22,9,10,11,26,12,24,20,21,27,25,15,16,17,7,28,14,23,13,19; counts entry=1000 fill; speed off
void __fastcall BuildPasTypeTables()
{
    tls_0.firstTable = (unsigned char *)getmem(0, tls_0.count);
    tls_0.secondTable = (unsigned char *)getmem(0, tls_0.count);
    for (unsigned i = 0; i < tls_0.count; ++i) {
        if (Contains(tls_0.first, i))
            tls_0.firstTable[i] = 1;
        else if (Contains(tls_0.second, i))
            tls_0.secondTable[i] = 1;
    }
    SbvFree(tls_0.first);
    SbvFree(tls_0.second);
}
