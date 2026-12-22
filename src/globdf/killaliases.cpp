// Global data-flow: kill the expressions that read a symbol through one of its aliases.
struct tagSYM;
struct AliasList {
    char pad_0[4];
    tagSYM *first;                              // +4
};
struct tagSYM {
    char pad_0[0xc];
    AliasList *aliases;                         // +0xc
    char pad_10[0x18];
    unsigned hash;                              // +0x28
};

// The map from a symbol to the number of its set in tls_e294.
struct AliasEntry {
    AliasEntry *next;
    tagSYM *sym;
    char pad_8[4];
    unsigned index;                             // +0xc
};
struct AliasMap {
    AliasEntry *buckets[0x400];
};

struct tagBV;
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);

extern __declspec(thread) AliasMap tls_858;
extern __declspec(thread) tagBV **tls_e294;
extern __declspec(thread) tagBV *tls_dd6c;
extern __declspec(thread) tagBV *tls_dd68;
extern __declspec(thread) tagBV *tls_dd64;

// @ 0x1018f8a0 forced 0,1,3,4,6,2/5; frame align pad
void GdfKillAliasesSym(tagSYM *sym)
{
    tagSYM *alias = sym->aliases->first;
    AliasEntry *e = tls_858.buckets[alias->hash & 0x3ff];
    while (e && e->sym != alias)
        e = e->next;
    unsigned index = e ? e->index : 0;          // set 0 for a symbol that the map does not have
    tagBV *bv = tls_e294[index];
    SbvOr(tls_dd6c, bv);
    SbvOr(tls_dd68, bv);
    SbvMinus(tls_dd64, bv);
}
