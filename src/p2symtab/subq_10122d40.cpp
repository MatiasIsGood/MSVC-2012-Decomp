// @ 0x10122d40 open 69%

#pragma pack(push, 1)
struct tagSYMBOL;
struct tagSYMTAB;
struct initil {
    int kind;
    initil *next;
    union { unsigned format; unsigned long key; initil *link; };
    union {
        struct { unsigned short size; union { char bytes[1]; char *data; short word; int number; int pair[2]; }; };
        struct { int field_c; unsigned long owner; tagSYMBOL *symbol; unsigned flags; };
    };
};
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    char *name;                     // 0x04
    void *mod;                      // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int number;                     // 0x43
    char field_47[3];
    union { tagSYMBOL *promoted; struct tagFUNCINFO *owner; };  // 0x4a
    union {
        void *references;           // 0x4e
        struct { char field_4e[14]; union { unsigned long target; unsigned char low; }; };
    };
};
#pragma pack(pop)

struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };
enum tagMEMPOOL { POOL_0 = 0 };
enum tagSSR_TYPE { SSR_X = 1 };

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
template <class T> class InterlockedCounter { public: volatile T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern InterlockedCounter<unsigned long> Key;
extern InterlockedCounter<unsigned long> L2Key;
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern __declspec(thread) char tls_0[];
extern __declspec(thread) tagSYMTAB Symtab0;
class FESYMMAP {
public:
    char field_0[0x1000];
    int TransferEntry(tagSYMBOL *, unsigned long);
};
extern __declspec(thread) FESYMMAP tls_858;
extern __declspec(thread) char tls_5924[0x70];

int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, int);
void SsrSegmap(tagSYMBOL *);
void datalloc(tagSYMBOL *);
void SsrAlignParam(tagSYMBOL *);
void MarkAsCompilerGenerated(tagSYMBOL *);
extern "C" void *__cdecl memset(void *, int, unsigned);
__declspec(noreturn) void __cdecl fatal(int, ...);

static __forceinline unsigned long NewKey()
{
    unsigned long key;
    if (Key.value == 0 || (key = _InterlockedIncrement((volatile long *)&Key.value)) == 0)
        fatal(0x37);
    return key - 1;
}
static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != (tagSYMBOL *)&tls_5924) {
            tls_858.TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36 &= ~0x10;
        }
        sym->key = key;
    }
}

tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned int basetype, long size,
    unsigned short sclass, enum tagMEMPOOL pool, int segclass, unsigned long flags, unsigned char align,
    int arg10, int arg11)
{
    int sz;
    tagSYMBOL *s;
    unsigned a;

    sz = ssr_sizeof(SSR_X);
    if (pool == (enum tagMEMPOOL)4 && *(tagSYMBOL **)(tls_0 + 0x3c0) != 0) {
        s = *(tagSYMBOL **)(tls_0 + 0x3c0);
        *(tagSYMBOL **)(tls_0 + 0x3c0) = s->link;
        memset(s, 0, sz);
    } else {
        s = (tagSYMBOL *)getmem(pool, sz);
    }
    s->name = name;
    s->mod = *(void **)(tls_0 + 0x850);
    a = (((((unsigned)sclass & 7) << 9) | ((unsigned)segclass & 0xf)) << 5) | (basetype & 0x1f) | (s->bits & 0xfffc3e00);
    s->storage = 1;
    s->field_35 = 0x26;
    s->size = size;
    s->bits = a;
    s->flags = flags | 0x2000;
    SetKey(s, NewKey());
    *(unsigned short *)((char *)s + 0x5d) = 1;
    if (arg11 == 0) {
        if (align == 0) {
            int n = 0;
            unsigned sz2 = (unsigned)size;
            if ((int)sz2 >= 8)
                sz2 = 8;
            while ((sz2 >>= 1) != 0)
                n++;
            s->field_40 = (s->field_40 & 0xf) | ((unsigned char)n << 4);
        } else {
            s->field_42 |= 0x20;
            s->field_40 = (unsigned char)(((unsigned char)(align - 1) << 4) | (s->field_40 & 0xf));
        }
    }
    if (sclass == 3)
        SsrAlignParam(s);
    else {
        SsrSegmap(s);
        if (s->flags & 0x480) {
            if (tab != &Symtab0 && sclass != 3) {
                struct SSRLISTNODE { SSRLISTNODE *next; tagSYMBOL *sym; };
                SSRLISTNODE *node = (SSRLISTNODE *)getmem(0, 8);
                node->sym = s;
                node->next = *(SSRLISTNODE **)(tls_0 + 0x108c0);
                *(SSRLISTNODE **)(tls_0 + 0x108c0) = node;
            }
        } else {
            datalloc(s);
        }
    }
    if (arg10 != 0)
        s = putsym(tab, s, 0);
    s->mod = *(void **)(tls_0 + 0x850);
    return s;
}
