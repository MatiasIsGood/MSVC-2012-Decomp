struct tagFUNC { char field_0[0xe8]; unsigned flags; };
struct tagSYMBOL {
    char field_0[0x18];
    long offset, size;
    unsigned flags, field_24, number;
    char field_2c[8];
    unsigned char kind;
    char field_35[10];
    unsigned char storage, alignment;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags;
    tagSYM *equiv;
    char field_10[0x24];
    tagSYM *nextLocal;
    char field_38[8];
    int slot;
    unsigned char flags44;
    char field_45[0x1f];
};
struct SymbolBlock { SymbolBlock *next; tagSYM *end; int field_8; tagSYM symbols[1]; };
struct SymbolTable { char field_0[0x10]; SymbolBlock *blocks; };
struct ThreadState { char field_0[0x1152c]; SymbolTable *table; };
struct Local { Local *next; tagSYMBOL *symbol; };
struct tagBV { void *head; unsigned char pool; };
enum tagMEMPOOL { StackPool = 9 };
extern __declspec(thread) char tls_0[];
extern __declspec(thread) long tls_dd14;
extern __declspec(thread) tagSYMBOL *tls_dd1c;
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
tagBV *BvAllocPbv(tagMEMPOOL);
tagSYM *SSGetBESym(tagSYMBOL *);
long allotemp(long, long);

class StackPack {
    Local *locals;
    char field_4[12];
    tagSYM *temps;
    int field_14;
    tagBV *allocated;
    static void unallocHelper(void *, tagSYMBOL *);
    void StkInitAllocation(tagFUNC *);
protected:
    void Init(tagFUNC *);
};

// @ 0x10091990 forced 0,7,8,9,1,6,2,5,3,4; conv ?StkInitAllocation@StackPack@@AAEXPAUtagFUNC@@@Z dead=0
void StackPack::Init(tagFUNC *func)
{
    walk_syms_with_context(1, this, unallocHelper);
    StkInitAllocation(func);
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    for (SymbolBlock *block = state->table->blocks; block; block = block->next) {
        for (tagSYM *sym = block->symbols; sym < block->end; ++sym) {
            if (sym->kind == 16)
                continue;
            sym->slot = -1;
            sym->flags44 &= ~1;
            if (sym->kind == 5) {
                sym->nextLocal = temps;
                temps = sym;
            }
        }
    }
    tagBV *bits = BvAllocPbv(StackPool);
    bits->pool = StackPool;
    allocated = bits;
}

// @ 0x10091a20 forced 0,2,4,1/3
void StackPack::StkInitAllocation(tagFUNC *func)
{
    tls_dd14 = 0;
    if (func->flags & 0x8000000)
        tls_dd14 = 16;
    if (tls_dd1c) {
        long offset = allotemp(tls_dd1c->size, 1 << (tls_dd1c->alignment >> 4));
        tls_dd1c->offset = offset;
        tls_dd1c->flags |= 0x800;
        SSGetBESym(tls_dd1c)->flags |= 0x20;
    }
}
