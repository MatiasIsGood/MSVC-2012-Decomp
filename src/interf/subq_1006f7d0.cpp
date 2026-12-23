// Register allocation: allocate the symbol alias information structures (interf.obj).
// Partial: the prologue and the shape of the main loop are reconstructed; the per-case work of the
// loop is not complete.
struct tagBV { int field_0; unsigned char field_4; };
struct tagSYM;

struct tagBV *BvAllocPbv(unsigned);
void SbvSetBit(tagBV *, unsigned);
void *SbvAlloc(tagBV *);
char *getmem(unsigned, unsigned);
tagSYM *SymMakeUserVar(tagSYM *);
void ItfSetSymNum(tagSYM *);
void SSSetPASIndex(tagSYM *, unsigned);
unsigned SSGetPASIndex(tagSYM *);
tagSYM *AddToPas(tagSYM *, tagSYM *, int);
int IsUsedUnaliasedGlobal(tagSYM *);
int IsKnownRestrictUserVar(tagSYM *);

extern tagSYM *g_103e7a94;
extern tagSYM *g_103e7a98;
extern unsigned BIT_masks[];
extern unsigned g_100013b4[];
extern __declspec(thread) char tls_0[];

#pragma pack(push, 1)
struct tagSYM {
    unsigned type;                // 0x00
    tagSYM *sym;                  // 0x04
    unsigned char kind;           // 0x08
    unsigned char fl5;            // 0x09
    unsigned char field_a;
    unsigned char fl7;            // 0x0b
    tagSYM *field_c;              // 0x0c
    char field_10[8];
    tagSYM *def;                  // 0x18
    char field_1c[4];
    unsigned bit;                 // 0x20
    char field_24[4];
    unsigned hash;                // 0x28
    char field_2c[0xc];
    tagBV *defs;                  // 0x38
    unsigned pasIndex;            // 0x3c
    char field_40[0x24];
};
#pragma pack(pop)

struct SymPool {
    SymPool *next;                // 0x00
    tagSYM *bump;                 // 0x04
    tagSYM *limit;                // 0x08
};

// @ 0x1006f7d0 open 9%
unsigned __fastcall AllocateSymAliasInfoStructs(int unused)
{
    unsigned defNo = 1;
    unsigned sharedPas = 0;
    unsigned sharedNum = 0;
    tagSYM *s;
    SymPool *pool;

    *(tagSYM **)(tls_0 + 0xec30) = (tagSYM *)getmem(0, 0x64);
    ((tagSYM *)*(tagSYM **)(tls_0 + 0xec30))->kind = 0xc;
    *(tagSYM **)(tls_0 + 0xec34) = (tagSYM *)getmem(0, 0x64);
    ((tagSYM *)*(tagSYM **)(tls_0 + 0xec34))->kind = 0xc;
    *(tagSYM **)(tls_0 + 0xec38) = (tagSYM *)getmem(0, 0x64);
    ((tagSYM *)*(tagSYM **)(tls_0 + 0xec38))->kind = 0xc;
    *(tagSYM **)(tls_0 + 0xec44) = (tagSYM *)getmem(0, 0x64);
    ((tagSYM *)*(tagSYM **)(tls_0 + 0xec44))->kind = 0xc;
    tagBV *pasAliased = BvAllocPbv(0);
    pasAliased->field_4 = 0;
    *(tagBV **)(tls_0 + 0xec14) = pasAliased;
    SymMakeUserVar(g_103e7a94);
    SymMakeUserVar(g_103e7a98);
    *(unsigned *)(tls_0 + 0xec50) = defNo;
    *(unsigned *)(tls_0 + 0xecec) = 0;
    *(unsigned *)(tls_0 + 0xecd8) = 0;
    tagBV *bv = BvAllocPbv(0);
    bv->field_4 = 0;
    *(tagBV **)(tls_0 + 0xecdc) = bv;
    *(unsigned *)(tls_0 + 0xece4) = 0;
    for (pool = *(SymPool **)(tls_0 + 0x11534); pool; pool = pool->next) {
        for (s = (tagSYM *)((char *)pool + 0xc); (char *)s < (char *)pool->bump;
             s = (tagSYM *)((char *)s + 0x64)) {
            (void)s;
        }
    }
    return defNo;
}
