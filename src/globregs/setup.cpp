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

// The compiler's per-thread state; it starts 8 bytes into the thread's block.
struct ThreadState {
    char pad_0[0xdf94];
    tagSYM **symbols;                           // +0xdf94, by symbol number
};
extern __declspec(thread) ThreadState tls_8;

unsigned long __fastcall SbvNext(tagBV *bv);
unsigned long __fastcall SbvFirstBitCommon(tagBV *a, tagBV *b);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned int size, unsigned int count);
enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

// @ 0x10053a80 forced 0,1,2,3,4,5,6,10,11,13,14,7,8,12,9
tagSYM *__fastcall SetUpSyms(tagSYM *sym, tagBV *bv, tagBV *bv2, int *out)
{
    int cur = *out;
    for (unsigned long i = SbvNext(bv); i != ~0ul; i = SbvNext(0)) {
        ThreadState *state = &tls_8;
        __assume(state != 0);                   // keeps the state's address apart from the member's offset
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
