// sdsu.obj, memallo.obj and wpautl.obj together: the top of an expression
// tree, the pool allocator, and setting a parameter's range.
// build: /Ob1
struct tagSYMBOL;
struct tagFUNC;

extern int tls_index;                                   // __tls_index
extern "C" unsigned long __readfsdword(unsigned long offset);

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// What sdsu.obj reads of a symbol: its kind/class word and the tuple that
// defines it (see tree_queries.cpp).
struct tagSYM {
    char field_0[0xc];
    int field_c;
    char field_10[8];
    class Tuple *definition;                            // 0x18
};

// An entry of the work list kept at tls_11458: a symbol with a definition.
struct SduEntry {
    SduEntry *next;
    tagSYM *sym;
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    int field_1c;                                       // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; };                // 0x24
    int field_28;                                       // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static __int64 __fastcall FixIval(__int64 value, TupleType type);
};

struct PoolBlock {
    PoolBlock *next;
    unsigned size;
};
struct pool_header {
    PoolBlock *first;
    char *field_4;
    unsigned field_8;
    char *field_c;
    unsigned field_10;
};
struct MEMALLO {
    pool_header pools[47];
    char field_3ac[0x9c];
    unsigned field_448[47], field_504[47], field_5c0[47];
};

// The thread's block: the allocator at +8, the SduEntry list at +0x11458.
struct SdsuThreadBlock {
    int field_0;
    int field_4;
    MEMALLO mallo;                                      // 0x8
    char pad_0[0x11458 - 0x8 - sizeof(MEMALLO)];
    SduEntry *list;                                     // 0x11458
};

enum tagMEMPOOL { MEMPOOL_12 = 0x12 };
enum FPMOperation { FPM_OP_14 = 0x14 };

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;                              // 0x00
    char field_4[0x24];
    __int64 field_28;                                   // 0x28
};
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    char field_1[3];
    tagWPARANGEDESC *range;
};

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freelst(MEMALLO *allocator, pool_header *header);
void *p2malloc(unsigned size);
__declspec(noreturn) void __cdecl fatal(int, ...);
extern "C" __declspec(dllimport) void *__stdcall InterlockedPopEntrySList(void *head);
extern "C" void *__cdecl malloc(unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned size);
extern char g_103f9978[];                               // MEMALLO::FreedPools

unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
unsigned char __fastcall WpaSetRangeHelper(Tuple *a, Tuple *b, Tuple **c, Tuple **d,
                                           unsigned char *e, unsigned char *f);
unsigned char __fastcall WpaEqualCondition(tagWPARANGEDESC *range, Tuple *low, Tuple *high,
                                           unsigned char flags);
tagWPARANGEDESC *__fastcall WpaSetRangeDesc(tagWPARANGEDESC *desc, Tuple *low, Tuple *high,
                                           unsigned char flags, unsigned char *x, tagMEMPOOL pool);

// The thread's block through fs:[0x2c] and the tls index, as the originals read it.
static __forceinline SdsuThreadBlock *ThreadBlock()
{
    return (SdsuThreadBlock *)((void **)__readfsdword(0x2c))[tls_index];
}

// The mask kept in a local, returned by value: that keeps the original's `and eax, 6` (docs/codegen.md).
static __forceinline int regKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1005fd90 open 87% regalloc: the head of the work-list removal is merged into the search loop and its TLS loads stay in a register here, where the original reloads tls_11458 three times and keeps sym in edx; the loop bottom also lays out the back edge as a fall-through
Tuple *__fastcall SduTreeTop(Tuple *t)
{
    int first = 1;
    SdsuThreadBlock *tls = ThreadBlock();
    tagSYM *sym;
    SduEntry *entry;

    tls->list = 0;
    for (;;) {
        if (!first) {
            Tuple *dst = t->dst;
            if ((t->flags & 1) && dst && regKindMask(dst) && (sym = dst->sym)->definition
                && tls->list) {
                if (tls->list->sym->field_c == sym->field_c
                    && tls->list->sym->definition == sym->definition) {
                    tls->list = tls->list->next;
                } else {
                    entry = tls->list;
                    while (entry->next) {
                        if (entry->next->sym->field_c == sym->field_c
                            && entry->next->sym->definition == sym->definition) {
                            entry->next = entry->next->next;
                            break;
                        }
                        entry = entry->next;
                    }
                }
            }
        }
        first = 0;
        for (Tuple *src = t->src; src; src = src->next) {
            sym = src->sym;
            if (regKindMask(src) && sym->definition) {
                entry = (SduEntry *)getmem(6, 8);
                entry->sym = sym;
                entry->next = tls->list;
                tls->list = entry;
            }
        }
        if (!tls->list)
            break;
        t = t->ud_link;
    }
    pool_header *h = &tls->mallo.pools[6];
    freelst(&tls->mallo, h);
    h->first = 0;
    h->field_8 = 0;
    h->field_4 = 0;
    h->field_10 = 0;
    h->field_c = 0;
    tls->mallo.field_448[6] = 0;
    tls->mallo.field_504[6] = 0;
    tls->mallo.field_5c0[6] = 0;
    return t;
}

#pragma optimize("t", on)
// The pool allocator: a block of `size` bytes out of pool number `pool` of the
// thread's MEMALLO.
// @ 0x10128440 open 84% regalloc: h stays folded into thread-block base + pool*0x14 and the popped pool spills to the frame here, where the original materialises h in esi and keeps the pool in ecx; the original frame is 8-aligned with an unused 4-byte slot, and its block order follows the profile
char *__fastcall getmem(unsigned pool, unsigned size)
{
    MEMALLO *m = &ThreadBlock()->mallo;
    unsigned n = (size + 7) & ~7u;
    pool_header *h = &m->pools[pool];

    if (n <= h->field_10) {
        char *p = h->field_c;
        h->field_c = p + n;
        h->field_10 -= n;
        return p;
    }
    if (n <= h->field_8) {
        char *p = h->field_4;
        h->field_4 = p + n;
        h->field_8 -= n;
        return p;
    }
    if (n > 0xff8) {
        PoolBlock *p = (PoolBlock *)malloc(n + 8);
        if (!p)
            fatal(2);
        if (h->first) {
            p->next = h->first->next;
            h->first->next = p;
            h->field_10 = 0;
        } else {
            h->first = p;
            p->next = 0;
            h->field_8 = 0;
        }
        p->size = n;
        memset(p + 1, 0, n & ~3u);
        return (char *)(p + 1);
    }
    PoolBlock *p = (PoolBlock *)InterlockedPopEntrySList(g_103f9978);
    if (!p) {
        p = (PoolBlock *)p2malloc(0x1000);
        p->size = 0xff8;
    }
    if (0xff8 - n < h->field_8) {
        p->next = h->first->next;
        h->first->next = p;
        h->field_10 = p->size - n;
        memset(p + 1, 0, p->size & ~3u);
        h->field_c = (char *)(p + 1) + n;
        return (char *)(p + 1);
    }
    p->next = h->first;
    h->field_10 = h->field_8;
    h->field_c = h->field_4;
    h->first = p;
    h->field_4 = (char *)(p + 1);
    h->field_8 = p->size - n;
    memset(p + 1, 0, p->size & ~3u);
    h->field_4 += n;
    return (char *)(p + 1);
}

#pragma optimize("", on)
// Sets the range of parameter `index` in `info` from the two tuples.