// Combine member symbol lists and the dense bit sets of each aggregate.
enum tagMEMPOOL { PoolDefault, PoolTemporary };
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
};
struct SymList {
    SymList *next;
    tagSYM *sym;
};
struct BitWord {
    unsigned low, high;
};
struct tagBV {
    BitWord *words;
    unsigned pool : 8;
    unsigned bitCount : 24;
};
struct Aggregate {
    Aggregate *next;
    unsigned index;
    tagBV *members;
};
struct ThreadState {
    char pad_0[0xebf0];
    SymList **symbols;
    tagBV **sets;
    char pad_ebf8[0xe0];
    Aggregate *aggregates;
};
extern __declspec(thread) ThreadState tls_0;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
tagBV *__fastcall FbvInit(tagBV *, tagMEMPOOL, unsigned long);
unsigned long __fastcall SbvNext(tagBV *);
char *__fastcall getmem(unsigned, unsigned);

// @ 0x100e1a00 open 90% regalloc: the member index spills across getmem and the two symbol table loads are folded together
void __fastcall ItfConstructAggregatePasSets(unsigned bits)
{
    for (Aggregate *p = tls_0.aggregates; p; p = p->next) {
        unsigned index = p->index;
        if (!tls_0.sets[index])
            tls_0.sets[index] = FbvInit(BvAllocPbv(PoolTemporary), PoolTemporary, bits);
        for (unsigned i = SbvNext(p->members); i != ~0u; i = SbvNext(0)) {
            SymList *head = tls_0.symbols[index];
            for (SymList *s = tls_0.symbols[i]; s; s = s->next) {
                tagSYM *sym = s->sym;
                if (sym->kind == 10 || sym->kind == 11)
                    continue;
                for (SymList *q = head; ; q = q->next) {
                    if (!q) {
                        SymList *item = (SymList *)getmem(0, sizeof(SymList));
                        item->sym = sym;
                        item->next = head;
                        head = item;
                        break;
                    }
                    if (q->sym == sym)
                        break;
                }
            }
            tls_0.symbols[index] = head;
            if (tls_0.sets[i]) {
                tagBV *src = tls_0.sets[i];
                BitWord *dst = tls_0.sets[index]->words;
                BitWord *in = src->words;
                unsigned n = (src->bitCount + 63) >> 6;
                do {
                    dst->low |= in->low;
                    dst->high |= in->high;
                    ++dst;
                    ++in;
                } while (--n);
            }
        }
    }
}
