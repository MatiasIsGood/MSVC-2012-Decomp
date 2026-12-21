// Allocate or recycle a symbol and add its bit to the register class's sparse set.
struct tagSYM {
    unsigned type;                          // 0x00
    tagSYM *source;                         // 0x04
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *representative;                 // 0x0c
    char pad_10[0x10];
    unsigned number;                        // 0x20
    char pad_24[0x10];
    tagSYM *next;                           // 0x34
    char pad_38[4];
    tagSYM *canonical;                      // 0x3c
    char pad_40[0x24];
};
struct tagSBV {
    unsigned base;
    unsigned low;
    unsigned high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
    signed char pool;
};
extern const int RegClass[];
struct BitMask {
    unsigned low, high;
};
extern const BitMask BIT_masks[];
struct TlsState {
    char pad_0[0xca20];
    tagSYM *byNumber[1024];                    // 0xca20
    char pad_da20[0x4e0];
    tagBV *byClass[8];                         // 0xdf00
    tagSYM *freeGlobreg;                       // 0xdf20
    char pad_df24[0x74];
    unsigned counter;                          // 0xdf98
};
extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long offset);

char *__fastcall getmem(unsigned pool, unsigned size);
tagSBV *__fastcall SbvAlloc(tagBV *set);

static __forceinline void SetBit(tagBV *set, unsigned number)
{
    unsigned base = number & ~63u;
    tagSBV **link = &set->head;
    tagSBV *block = *link;
    while (block) {
        if (block->base >= base)
            break;
        link = &block->next;
        block = *link;
    }
    if (!block || block->base != base) {
        block = SbvAlloc(set);
        block->base = base;
        block->next = *link;
        *link = block;
    }
    unsigned bit = number & 63;
    block->low |= BIT_masks[bit].low;
    block->high |= BIT_masks[bit].high;
}

// @ 0x10188eb0 open 85% regalloc: one fewer spill, free-list load shared with the test and cold paths inline
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym)
{
    if (sym->canonical)
        sym = sym->canonical;
    TlsState *tls = ((TlsState **)__readfsdword(0x2c))[tls_index];
    tagSYM *node;
    if (tls->freeGlobreg != 0) {
        node = tls->freeGlobreg;
        tls->freeGlobreg = node->next;
    } else {
        node = (tagSYM *)getmem(0xf, sizeof(tagSYM));
        node->number = tls->counter;
        ++tls->counter;
    }
    node->flags |= 1;
    node->source = sym;
    node->representative = node;
    node->kind = 2;

    unsigned number = node->number;
    tagBV *set = tls->byClass[RegClass[(sym->type >> 12) & 31]];
    SetBit(set, number);

    unsigned bucket = node->number & 1023;
    node->next = tls->byNumber[bucket];
    tls->byNumber[bucket] = node;
    return node;
}
