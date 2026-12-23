// Frees the temporary symbols no tuple refers to and returns how many chains went.
struct tagSYMBOL;
struct tagBV;

struct tagSYM {
    unsigned type;          // 0x00
    tagSYMBOL *symbol;      // 0x04
    unsigned char storage;  // 0x08
    unsigned char flags_9;
    unsigned char flags_a;  // 0x0a
    unsigned char flags_b;
    tagSYM *base;           // 0x0c
    tagSYM *nextEquiv;      // 0x10
    char field_14[8];
    unsigned long number;   // 0x20
    char field_24[8];
    long frameOffset;       // 0x2c: the free-list link once freed
    char field_30[0x34];    // rest of the 0x64-byte symbol
};

struct SymTable {
    char field_0[0x10];
    struct SymBlock *blocks;   // 0x10
    char field_14[0x18];
    tagSYM *freeTmp;        // 0x2c
    tagSYM *freeFrame;      // 0x30
    tagSYM *freeGlobal;     // 0x34
    tagSYM *freeOther;      // 0x38
    char field_3c[4];
    tagBV *promoted;        // 0x40
    tagBV *field_44;        // 0x44
    tagBV *equivs;          // 0x48
};

struct SymBlock {
    SymBlock *next;         // 0x00
    tagSYM *end;            // 0x04
    unsigned field_8;       // 0x08
    tagSYM symbols[1];      // 0x0c, 0x64 bytes each
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned field_e4;      // 0xe4
};

extern __declspec(thread) SymTable *tls_11534;
extern __declspec(thread) void *tls_123f4;

void __fastcall SymWalkFunction(tagFUNC *f, void *callback, int);
void __fastcall SymMarkVisited();
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);

// @ 0x10090610 open 73%
int __fastcall SymGarbageCollection(tagFUNC *f)
{
    int freed = 0;
    if ((f->field_e4 & 0x80000) && tls_123f4 == 0)
        return 0;
    SymWalkFunction(f, (void *)SymMarkVisited, 0);
    SymTable *table = tls_11534;
    for (SymBlock *pool = table->blocks; pool != 0; pool = pool->next) {
        for (tagSYM *s = pool->symbols; s < pool->end; s++) {
            if (s->storage == 0x10)
                continue;
            if (s->storage != 3 || s->base != s)
                continue;
            int any = 0;
            tagSYM *p = s;
            do {
                if (p->flags_a & 2) {
                    p->flags_a &= ~2;
                    any = 1;
                }
                p = p->nextEquiv;
            } while (p != 0);
            if (any)
                continue;
            freed++;
            if (s->symbol != 0)
                SSSetBESym(s->symbol, 0);
            unsigned char st = s->storage;
            p = s;
            do {
                tagSYM *next = p->nextEquiv;
                unsigned long key = p->number;
                p->storage = 0x10;
                switch (st) {
                case 3:
                    p->frameOffset = (long)table->freeTmp;
                    table->freeTmp = p;
                    break;
                case 4:
                case 5:
                    SbvClrBit(table->promoted, key);
                    p->frameOffset = (long)table->freeFrame;
                    table->freeFrame = p;
                    break;
                case 6:
                case 7:
                case 8:
                    SbvClrBit(table->field_44, key);
                    SbvClrBit(table->equivs, key);
                    p->frameOffset = (long)table->freeGlobal;
                    table->freeGlobal = p;
                    break;
                default:
                    p->frameOffset = (long)table->freeOther;
                    table->freeOther = p;
                    break;
                }
                p = next;
            } while (p != 0);
        }
    }
    return freed;
}
