// Spreads what definitions may point at to the definitions made from them, until nothing changes (interf.obj).

struct tagBV;
struct tagPAS;

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 10 and 11 are never listed, 14 has a list of its own
    unsigned char flags;            // 0x09
    unsigned char field_a[2];
    tagSYM *base;                   // 0x0c
    unsigned char field_10[0x34 - 0x10];
    tagPAS *pas;                    // 0x34
};

struct tagPAS {
    tagPAS *next;                   // 0x00
    tagSYM *sym;                    // 0x04
};

struct DefTuple {
    unsigned char field_0[0x38];
    tagSYM *sym;                    // 0x38
};

struct DEFINFO {
    DefTuple *def;                  // 0x00
    tagPAS *pas;                    // 0x04
    tagBV *sources;                 // 0x08: the definitions this one is made from
    unsigned char field_c[8];
    tagPAS *taken;                  // 0x14
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned long remaining[2];
};

char *getmem(unsigned pool, unsigned size);
int SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagPAS *AddToPas(tagPAS *list, tagSYM *sym, int pool);

extern __declspec(thread) DEFINFO *tls_ec28;
extern __declspec(thread) tagSYM *tls_ec30;     // stands for anything

// AddToPas, inlined.
static __forceinline tagPAS *Add(tagPAS *list, tagSYM *sym, int pool)
{
    unsigned char kind = sym->kind;
    if (kind == 10 || kind == 11)
        return list;
    for (tagPAS *p = list; p; p = p->next)
        if (p->sym == sym)
            return list;
    tagPAS *node = (tagPAS *)getmem(pool, sizeof(tagPAS));
    node->sym = sym;
    node->next = list;
    return node;
}
