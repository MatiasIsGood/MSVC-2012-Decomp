// Propagate points-at information through the symbol's alias chain.
enum tagMEMPOOL : int;
struct tagBV;

struct tagSYMBOL;
struct tagSYM;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

struct Access {
    Access *next;
    unsigned index;
    union { unsigned sourceIndex; tagBV *points; };
    tagSYM *base;
    int size;
    unsigned flags;
};

struct SymInfo {
    char field_0[8];
    Access *accesses;
    tagSYM *aliases;
};

struct tagSYM {
    int field_0;
    tagSYMBOL *fe;
    unsigned char kind, flags;
    char field_a[2];
    tagSYM *owner;
    tagSYM *next;
    char field_14[0x14];
    long offset;
    char field_2c[0xc];
    union { SymInfo *info; tagPAS *uses; };
    union { unsigned long bit; tagBV *bits; };
};

struct PasEntry {
    int field_0;
    tagPAS *list;
    char field_8[0x10];
};

extern __declspec(thread) tagPAS **tls_ebf0;
extern __declspec(thread) tagBV **tls_ebf4;
extern __declspec(thread) PasEntry *tls_ec28;
extern __declspec(thread) tagBV *tls_ec84;

tagPAS *AddToPas(tagPAS *, tagSYM *, int);
void SetDerefSymBits(tagSYM *, tagBV *, int, int);
void SbvSetBit(tagBV *, unsigned long);
void FbvSetBit(tagBV *, unsigned long);

extern __declspec(thread) unsigned tls_ec64;
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
tagBV *FbvCreateFrom(tagBV *);
tagSYM *GetSymWithOffset(tagSYM *, long);
unsigned SSGetPASIndex(tagSYMBOL *);

// @ 0x101a7d60 open 85% layout: the original moves all the nonempty-list processing and the recursive tail into cold code
void ComputeAliasedSymPointsAtSets(tagSYM *sym, unsigned size, tagSYM *root)
{
    Access *access = sym->info->accesses;
    if (access) {
        tagBV *bits = FbvCreate((tagMEMPOOL)1, size);
        int used = 0;
        tagPAS *extra = 0;
        for (tagPAS *p = tls_ec28[tls_ec64 + sym->bit].list; p;) {
            tagPAS *next = p->next;
            if (p->sym->kind != 12 && p->sym->kind != 14) {
                FbvSetBit(bits, p->sym->bit);
                if (p->sym->kind == 7 || p->sym->kind == 8) {
                    p->next = extra;
                    extra = p;
                }
            }
            p = next;
        }
        for (; access; access = access->next) {
            SbvSetBit(tls_ec84, access->index);
            if (extra) {
                for (tagPAS *item = extra; item; item = item->next)
                    tls_ebf0[access->index] = AddToPas(tls_ebf0[access->index], item->sym, 0);
                tagPAS *source = tls_ebf0[access->sourceIndex];
                if (source)
                    tls_ebf0[access->index] = AddToPas(tls_ebf0[access->index], source->sym, 0);
            } else {
                tls_ebf0[access->index] = tls_ebf0[access->sourceIndex];
            }

            tagBV *set;
            if (used) {
                set = FbvCreateFrom(bits);
            } else {
                set = bits;
                used = 1;
            }
            tls_ebf4[access->index] = set;
            long offset = access->base->offset;
            int length = access->size;
            if (offset <= 0) {
                for (tagPAS *p = tls_ec28[tls_ec64 + sym->bit].list; p; p = p->next) {
                    if (p->sym->kind == 14)
                        SetDerefSymBits(p->sym, set, offset, length);
                }
            } else {
                for (tagPAS *p = tls_ec28[tls_ec64 + sym->bit].list; p; p = p->next) {
                    tagSYM *item = p->sym;
                    if (item->kind == 14)
                        SetDerefSymBits(GetSymWithOffset(item, item->offset + offset), set, offset, length);
                }
            }

            for (tagPAS *p = tls_ebf0[access->index]; p; p = p->next) {
                if (p->sym->kind == 12) {
                    for (tagPAS *u = p->sym->uses; u; u = u->next) {
                        unsigned index = SSGetPASIndex(u->sym->fe);
                        if (!tls_ebf4[index])
                            tls_ebf4[index] = FbvCreate((tagMEMPOOL)1, size);
                        for (tagSYM *alias = sym->info->aliases; alias; alias = alias->next)
                            FbvSetBit(tls_ebf4[index], alias->bit);
                    }
                }
            }
        }
    }
    for (tagSYM *alias = sym->info->aliases; alias; alias = alias->next)
        if (alias->info)
            ComputeAliasedSymPointsAtSets(alias, size, root);
}
