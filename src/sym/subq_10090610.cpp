// Frees the compiler temporaries no tuple refers to (sym.obj).
struct tagSYMBOL;
struct tagBV;
struct tagSYMWALKDATA;

// A back-end symbol, 0x64 bytes.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;          // +0x04
    unsigned char kind;         // +0x08
    unsigned char field_9;
    unsigned char flags;        // +0x0a: bit 1 marks a symbol the tuples name
    unsigned char field_b;
    tagSYM *base;               // +0x0c
    tagSYM *equivNext;          // +0x10
    char field_14[0xc];
    unsigned long key;          // +0x20
    char field_24[8];
    tagSYM *freeNext;           // +0x2c
    char field_30[0x64 - 0x30];
};

// A block of 32 symbols whose keys follow each other.
struct tagSYMPOOL {
    tagSYMPOOL *next;           // +0
    tagSYM *free;               // +4: the first slot not handed out
    tagSYM *end;                // +8
    tagSYM slots[32];           // +0xc
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    char field_0[0x10];
    tagSYMPOOL *firstPool;      // +0x10
    char field_14[0x18];
    tagSYM *freeTemps;          // +0x2c
    tagSYM *freeFrame;          // +0x30
    tagSYM *freeGlobals;        // +0x34
    tagSYM *freeOther;          // +0x38
    char field_3c[4];
    tagBV *frameKeys;           // +0x40
    tagBV *globalKeys;          // +0x44
    tagBV *modGlobalKeys;       // +0x48
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned long flags;        // +0xe4
};

struct tagSYMWALKDATA {
    tagSYM **slot;
    int field_4, field_8, field_c;
    void *context;
};

extern __declspec(thread) tagBESYMTAB *tls_11534;
extern __declspec(thread) int tls_123f4;

void __fastcall SymWalkFunction(tagFUNC *func, void (__fastcall *callback)(tagSYMWALKDATA *),
                                int context);
void __fastcall SymMarkVisited(tagSYMWALKDATA *walk);
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);

// Puts every symbol of the chain on the free list of its class (SymFree).
static __forceinline void FreeChain(tagSYM *s)
{
    unsigned char kind = s->kind;
    if (s->symbol)
        SSSetBESym(s->symbol, 0);
    tagSYM *next;
    unsigned long key;
    do {
        next = s->equivNext;
        key = s->key;
        s->kind = 0x10;
        switch (kind) {
        case 3:
            s->freeNext = tls_11534->freeTemps;
            tls_11534->freeTemps = s;
            break;
        case 4:
            SbvClrBit(tls_11534->frameKeys, key);
            s->freeNext = tls_11534->freeFrame;
            tls_11534->freeFrame = s;
            break;
        case 5:
            SbvClrBit(tls_11534->frameKeys, key);
            s->freeNext = tls_11534->freeFrame;
            tls_11534->freeFrame = s;
            break;
        case 6:
            s->freeNext = tls_11534->freeTemps;
            tls_11534->freeTemps = s;
            break;
        case 7:
            SbvClrBit(tls_11534->globalKeys, key);
            SbvClrBit(tls_11534->modGlobalKeys, key);
            s->freeNext = tls_11534->freeGlobals;
            tls_11534->freeGlobals = s;
            break;
        case 8:
            SbvClrBit(tls_11534->globalKeys, key);
            SbvClrBit(tls_11534->modGlobalKeys, key);
            s->freeNext = tls_11534->freeGlobals;
            tls_11534->freeGlobals = s;
            break;
        case 9:
            s->freeNext = tls_11534->freeOther;
            tls_11534->freeOther = s;
            break;
        case 10:
            s->freeNext = tls_11534->freeOther;
            tls_11534->freeOther = s;
            break;
        case 11:
            s->freeNext = tls_11534->freeOther;
            tls_11534->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s != 0);
}

// @ 0x10090610 open 76% layout: the source follows the 2005 SymGarbageCollection (mark the chain the tuples name, free unmarked SK_TMP chains through an inlined SymFree), but the profiled build's block order (cold SymFree bodies, SSSetBESym path, switch table), its register allocation (TLS base in ebx, freed in esi, kind spilled as a byte) and stack slots differ; proving it needs an explicit layout order plus reg/slot forces
int __fastcall SymGarbageCollection(tagFUNC *func)
{
    int freed = 0;
    if ((func->flags & 0x80000) && !tls_123f4)
        return 0;
    SymWalkFunction(func, SymMarkVisited, 0);
    for (tagSYMPOOL *pool = tls_11534->firstPool; pool != 0; pool = pool->next) {
        for (tagSYM *s = pool->slots; s < pool->free; s++) {
            if (s->kind == 0x10)
                continue;
            if (s->kind == 3 && s->base == s) {
                int any = 0;
                for (tagSYM *p = s; p != 0; p = p->equivNext) {
                    if (p->flags & 2) {
                        p->flags &= ~2;
                        any = 1;
                    }
                }
                if (!any) {
                    freed++;
                    FreeChain(s);
                }
            }
        }
    }
    return freed;
}
