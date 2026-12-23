// Frees a symbol and the rest of its equivalence chain onto the free lists of its kind.
struct tagSYMBOL;
class TupleType {
public:
    unsigned bits;
};
struct tagBV;

// One symbol of the compiler's symbol table.
struct tagSYM {
    TupleType type;            // 0x00
    tagSYMBOL *symbol;         // 0x04
    unsigned char storage;     // 0x08
    char field_9[3];
    tagSYM *base;              // 0x0c
    tagSYM *nextEquiv;         // 0x10
    char field_14[8];
    unsigned long number;      // 0x20
    char field_24[8];
    long frameOffset;          // 0x2c: the free-list link once freed
};

// The per-thread symbol table and its free lists.
struct SymTable {
    char field_0[0x2c];
    tagSYM *freeTmp;           // 0x2c
    tagSYM *freeFrame;         // 0x30
    tagSYM *freeGlobal;        // 0x34
    tagSYM *freeOther;         // 0x38
    char field_3c[4];
    tagBV *promoted;           // 0x40
    tagBV *field_44;           // 0x44
    tagBV *equivs;             // 0x48
};
extern __declspec(thread) SymTable *tls_11534;

struct tagSYMBOL {
    char field_0[0x28];
    unsigned key;              // 0x28
};

// The symbol -> backend symbol map lives at offset 0x850 of the thread state.
struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
extern __declspec(thread) char tls_8[];

void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
char *getmem(unsigned pool, unsigned size);

// @ 0x10060ef0 open 63%
void __fastcall SymFree(tagSYM *s)
{
    unsigned char storage = s->storage;
    if (s->symbol != 0) {
        BeSymMap *map = (BeSymMap *)(tls_8 + 0x850);
        BeSymEntry **bucket = &map->buckets[s->symbol->key & 0x3ff];
        BeSymEntry *entry = *bucket;
        while (entry && entry->sym != s->symbol)
            entry = entry->next;
        if (!entry) {
            entry = (BeSymEntry *)getmem(0, 0x18);
            entry->sym = s->symbol;
            entry->next = *bucket;
            *bucket = entry;
        }
        entry->beSym = 0;
    }
    for (;;) {
        tagSYM *next = s->nextEquiv;
        unsigned long key = s->number;
        s->storage = 0x10;
        switch (storage) {
        case 3:
            s->frameOffset = (long)tls_11534->freeTmp;
            tls_11534->freeTmp = s;
            break;
        case 4:
        case 5:
            SbvClrBit(tls_11534->promoted, key);
            s->frameOffset = (long)tls_11534->freeFrame;
            tls_11534->freeFrame = s;
            break;
        case 6:
        case 7:
        case 8:
            SbvClrBit(tls_11534->field_44, key);
            SbvClrBit(tls_11534->equivs, key);
            s->frameOffset = (long)tls_11534->freeGlobal;
            tls_11534->freeGlobal = s;
            break;
        default:
            s->frameOffset = (long)tls_11534->freeOther;
            tls_11534->freeOther = s;
            break;
        }
        s = next;
        if (s == 0)
            return;
        storage = s->storage;
    }
}
