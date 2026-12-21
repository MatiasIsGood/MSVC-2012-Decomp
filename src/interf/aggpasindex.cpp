// Reuse an aggregate points-at set with the same kind and members, or number a new one.
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
};
extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];
char *__fastcall getmem(unsigned pool, unsigned size);

struct AggList {
    AggList *next;
    unsigned index;
    tagBV *members;
    int kind;
    int field_10;
};
struct ThreadState {
    char pad_0[0xec48];
    unsigned next;
    char pad_ec4c[0x8c];
    AggList *aggregates;
    tagBV *indices;
    unsigned field_ece0;
    unsigned count;
};
extern __declspec(thread) ThreadState tls_0;
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);

// @ 0x100b8b10 forced 0,1,2,3,8,4,5,6,9,12,10,7,11; counts entry=1000 fill; speed off; shrinkwrap off; reg t292 ecx; reg t293 eax
unsigned __fastcall ItfGenAggregatePasIndex(tagBV *bv, int kind, int *out)
{
    for (AggList *p = tls_0.aggregates; p; p = p->next) {
        if (kind == p->kind && SbvCmp(p->members, bv)) {
            // Read the index before clearing the output indicator.
            unsigned index = p->index;
            *out = 0;
            return index;
        }
    }
    if (++tls_0.count == 0x100)
        tls_0.field_ece0 = 0;
    *out = 1;
    AggList *entry = (AggList *)getmem(0, sizeof(AggList));
    entry->index = tls_0.next;
    ++tls_0.next;
    entry->members = bv;
    entry->kind = kind;
    entry->next = tls_0.aggregates;
    tls_0.aggregates = entry;

    unsigned bit = entry->index;
    tagSBV *node = SbvGetOrAddNode(tls_0.indices, bit);
    bit &= 63;
    node->low |= (unsigned)BIT_masks[bit];
    node->high |= g_100013b4[bit * 2];
    return entry->index;
}
