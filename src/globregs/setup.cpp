// Link symbols in enumeration order, reusing a common lifetime bit when possible.
struct tagSYM;
struct tagBV {
    void *head;
    unsigned char pool;
};
struct LifetimeNode {
    LifetimeNode *next;
    tagBV *bits;
};
struct SymInfo {
    char pad_0[0xc];
    LifetimeNode *lifetimes;
    tagSYM *next;
    unsigned long bit;
};
struct tagSYM {
    char pad_0[0x34];
    tagSYM *previous;
    SymInfo *info;
};

struct ThreadState {
    char pad_8[0xdf94];
    tagSYM **symbols;                          // 0xdf9c
};
struct ThreadBlock {
    char pad_0[8];
    ThreadState state;
};
extern __declspec(thread) ThreadBlock tls_block;

unsigned long __fastcall SbvNext(tagBV *bv);
unsigned long __fastcall SbvFirstBitCommon(tagBV *a, tagBV *b);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned int size, unsigned int count);
enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

// @ 0x10053a80 open 94% regalloc: TLS base computed before SbvNext, iterator and common bit have different spill sites
tagSYM *__fastcall SetUpSyms(tagSYM *sym, tagBV *bv, tagBV *bv2, int *out)
{
    int cur = *out;
    ThreadState *state = &tls_block.state;
    for (unsigned long i = SbvNext(bv); i != ~0ul; i = SbvNext(0)) {
        tagSYM *s = state->symbols[i];
        s->previous = sym;
        if (sym)
            sym->info->next = s;
        s->info->next = 0;
        sym = s;

        LifetimeNode *match;
        unsigned long bit;
        if (bv2->head) {
            for (match = s->info->lifetimes; match; match = match->next) {
                bit = SbvFirstBitCommon(match->bits, bv2);
                if (bit != ~0ul)
                    break;
            }
        } else {
            match = 0;
        }
        if (match) {
            s->info->bit = bit;
        } else {
            SbvSetBit(bv2, cur);
            LifetimeNode *created = (LifetimeNode *)getmem(8, sizeof(LifetimeNode));
            tagBV *bits = BvAllocPbv(MEMPOOL_9);
            bits->pool = 9;
            created->bits = bits;
            SbvSetBit(bits, cur);
            created->next = s->info->lifetimes;
            s->info->lifetimes = created;
            s->info->bit = cur++;
        }
    }
    *out = cur;
    return sym;
}
