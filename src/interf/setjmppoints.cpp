// Populate points-at lists and dense bit vectors for the setjmp sites
// and for each function interference entry.
enum tagMEMPOOL { DefaultPool, SetPool };
struct tagBV;
struct AliasInfo {
    char pad_0[0x10];
    void *next;
};
struct tagSYM {
    char pad_0[9];
    unsigned char flags;
    char pad_a[2];
    AliasInfo *info;
    char pad_10[0x28];
    void *members;
    union { unsigned bit; tagBV *bits; };
};
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSETJMPLIST {
    tagSETJMPLIST *next;
    tagBV *snapshot;
    class Tuple *site;
    tagPAS *symbols;
    unsigned index;
};
struct tagFUNCINTERF {
    tagFUNCINTERF *next;
    char pad_4[8];
    tagPAS *symbols;
    unsigned index;
};
struct ThreadState {
    char pad_0[0xebf0];
    tagPAS **symbols;
    tagBV **sets;
    char pad_ebf8[0x38];
    tagSYM *first;
    tagSYM *second;
};
extern __declspec(thread) ThreadState tls_0;
tagBV *__fastcall FbvCreate(tagMEMPOOL, unsigned long);
void __fastcall FbvOr(tagBV *, tagBV *);
void __fastcall FbvSetBit(tagBV *, unsigned long);
void __fastcall SymSetAddrTaken(tagSYM *);
tagPAS *__fastcall AddToPas(tagPAS *, tagSYM *, int);

// @ 0x101aeb40 forced 0,1,2,3,4,8,9,10,11,13,14,15,16,17,18,19,20,21,22,23,24,25,5,7,6/12
void __fastcall AddSetjmpPointsAtSets(tagSETJMPLIST *sites, tagFUNCINTERF *funcs, unsigned bits)
{
    for (; sites; sites = sites->next) {
        tagBV *v = FbvCreate(SetPool, bits);
        tls_0.sets[sites->index] = v;
        for (tagPAS *p = sites->symbols; p; p = p->next) {
            FbvSetBit(v, p->sym->bit);
            tagSYM *s = p->sym;
            if (!(s->flags & 2)) {
                if (s->info->next)
                    SymSetAddrTaken(s);
                else
                    s->flags |= 2;
            }
        }
        if (tls_0.first->bits)
            FbvOr(v, tls_0.first->bits);
        else
            FbvSetBit(v, 0);
        if (tls_0.second->bits)
            FbvOr(v, tls_0.second->bits);
        sites->symbols = AddToPas(sites->symbols, tls_0.first, 0);
        if (tls_0.second->members)
            sites->symbols = AddToPas(sites->symbols, tls_0.second, 0);
        tls_0.symbols[sites->index] = sites->symbols;
    }
    for (; funcs; funcs = funcs->next) {
        tls_0.symbols[funcs->index] = funcs->symbols;
        tagBV *v = FbvCreate(SetPool, bits);
        tls_0.sets[funcs->index] = v;
        for (tagPAS *p = funcs->symbols; p; p = p->next)
            FbvSetBit(v, p->sym->bit);
    }
}
