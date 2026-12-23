// @ 0x10120c40 open 53% other: the rekey block of the front-end map and the kind-9 jump-table switch are not reproduced; s moves from EDI to ESI
// ModPutL2Ssr: merge a symbol into the L2 tables, or give it a fresh L2 key.

struct tagSYMBOL;
struct tagMOD;
struct tagSYMLIST;
struct tagHASHBUCKET;
struct tagSSRMAP;

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *nextL2;                   // 0x00
    char *name;                         // 0x04
    tagMOD *module;                     // 0x08
    tagSYMBOL *segment;                 // 0x0c
    int field_10[3];
    int type;                           // 0x1c
    int flags;                          // 0x20
    int field_24;
    union { int signatureIndex; unsigned long key; }; // 0x28
    int field_2c[2];
    unsigned char kind;                 // 0x34
    unsigned char field_35;
    unsigned char flags36;              // 0x36
    unsigned char field_37[4];
    unsigned typeInfo;                  // 0x3b
    unsigned char flags3f;              // 0x3f
    unsigned char field_40[2];
    unsigned char flags42;
    unsigned char field_43[8];
    unsigned char storageClass;         // 0x4b
    unsigned char field_4c[6];           // 0x4c
    unsigned field_52;                  // 0x52
    unsigned char field_56[6];
    unsigned char flags5c;              // 0x5c
};
#pragma pack(pop)

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};

struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    unsigned long hash;
    tagSYMBOL *symbol;
};

template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
extern unsigned long Key;
extern tagSYMBOL *L2Symtab[0x4000];
extern tagHASHBUCKET *L2NameSymtab[1];
extern tagSYMBOL *GlobTypedefList;
extern tagMOD *g_103e81b4;
extern tagSYMLIST *g_103e81ac;
extern tagSYMLIST *g_103e81a8;
extern tagSYMLIST *g_103e81b0;
extern __declspec(thread) tagMOD *tls_850;
extern const unsigned short g_10028ab0[];
extern void __declspec(noreturn) __fastcall assert(const unsigned short *, int);

tagSYMBOL *__fastcall ModFindL2Ssr(tagSYMBOL *sym, unsigned long hash, int flags);
char *__fastcall getmem(unsigned pool, unsigned size);
char *__fastcall pstrdup(const char *s, unsigned pool);

static __forceinline unsigned long ModHashName(const char *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    char first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}

static unsigned nameBucket(unsigned long hash)
{
    return (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
}

static __forceinline int ModDontMergeSymbol(tagSYMBOL *s)
{
    if (!s->name)
        return 1;
    switch (s->kind) {
    case 1:
        if ((s->typeInfo & 0x1e0) == 0x80)
            return 1;
        if ((s->flags & 0x200000) && (s->flags & 0x1000000))
            return 1;
        break;
    case 3:
        return 1;
    case 4:
        if ((s->typeInfo & 0x1e0) == 0x60)
            return 1;
        break;
    case 9:
        switch (s->field_4c[0]) {
        case 0: case 9: case 14: case 16: case 18: case 19: case 20:
        case 26: case 27: case 32:
            return 1;
        }
        if (((s->field_52 & 0xa00) && s->field_4c[0] == 4) || s->storageClass == 7)
            return 1;
    }
    return 0;
}

extern __declspec(thread) tagHASHBUCKET *tls_44c;

#include <string.h>
#pragma intrinsic(memset)

template <class T> static __forceinline T *MscListNew(int pool, T **freeList)
{
    T *node;
    if (freeList && *freeList) {
        node = *freeList;
        *freeList = node->next;
        memset(node, 0, sizeof(T));
    } else {
        node = (T *)getmem(pool, sizeof(T));
    }
    return node;
}

static __forceinline void ModAddSsrInNameSymtab(tagSYMBOL *sym, unsigned long hash)
{
    if (ModDontMergeSymbol(sym))
        return;
    tagHASHBUCKET *b = MscListNew(0, &tls_44c);
    unsigned bucket = nameBucket(hash);
    b->symbol = sym;
    b->hash = hash;
    b->next = L2NameSymtab[bucket];
    L2NameSymtab[bucket] = b;
}

static __forceinline void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4 && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac);
        entry->sym = sym;
        entry->next = g_103e81a8;
        g_103e81a8 = entry;
    }
}

long __cdecl _InterlockedDecrement(long volatile *);

tagSYMBOL *__fastcall ModPutL2Ssr(tagSYMBOL *s)
{
    unsigned long h = ModHashName(s->name);
    tagSYMBOL *r = ModFindL2Ssr(s, h, 1);
    if (r)
        return r;
    if (s->kind == 8 || s->kind == 0xb) {
        s->nextL2 = GlobTypedefList;
        GlobTypedefList = s;
        s->module = tls_850;
        return s;
    }
    if (!s->name)
        s->name = pstrdup(s->name, 4);
    unsigned long k = (unsigned long)_InterlockedDecrement((volatile long *)&L2Key.value);
    if (k <= Key)
        assert(g_10028ab0, 0x204);
    s->key = k;
    unsigned b = (k ^ (k >> 16)) & 0x3fff;
    s->nextL2 = L2Symtab[b];
    L2Symtab[b] = s;
    ModAddSsrInNameSymtab(s, h);
    if (tls_850 == g_103e81b4)
        ModAddToSsrList(s);
    return s;
}
