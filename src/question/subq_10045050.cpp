// Decides whether the ?: in t is worth lowering without jumps.
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;                         // 8
    char field_9[0xf];
    Tuple *def;                                 // 18
};
class Tuple {
public:
    int field_0;                                // 0
    Tuple *next;                                // 4
    int opcode;                                 // 8
    unsigned char kind;                         // c
    unsigned char marks;                        // d
    char field_e[2];
    unsigned type;                              // 10
    char field_14[4];
    Tuple *prev;                                // 18
    unsigned flags;                             // 1c
    char field_20[4];
    tagSYM *sym;                                // 24
    char field_28[8];
    Tuple *src;                                 // 30
    Tuple *dst;                                 // 34
    char field_38[4];
    unsigned char field_3c;                     // 3c
};

struct ThreadState {
    char pad_0[0xdcf4];
    unsigned field_dcf4;                        // dcf4
    char pad_1[0x10];
    unsigned field_dd08;                        // dd08
    char pad_2[0x123f4 - 0xdd0c];
    unsigned field_123f4;                       // 123f4
};
extern __declspec(thread) ThreadState tls_0;

extern int FWvmSafe;
extern unsigned char g_10006140[];
typedef Tuple *(*Pattern)(Tuple *, unsigned *, int);
extern Pattern const g_100060c4[3];

int __fastcall LoIsAlignedLoadCandidate(Tuple *t);

static __forceinline int HasIntBase(unsigned bits)
{
    int mask = (1 << (bits >> 12 & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsSymLeaf(Tuple *t)
{
    return ((1 << t->kind) & 6) && t->sym->def;
}

// @ 0x10045050 open 79% regalloc: TLS access order differs (tls_index before fs:[0x2c] in the original), the pattern loop is a pointer walk instead of an index, and the [t+0x3c] / tls 0x123f4 tests are ordered after the leaf-kind tests
int __fastcall QuesNoJumpsNeeded(Tuple *t)
{
    Tuple *l;
    Tuple *d;
    unsigned cost;
    unsigned limit;

    if (tls_0.field_dcf4 == 0 || FWvmSafe != 0)
        return 0;
    if (!HasIntBase(t->src->sym->def->type))
        return 0;
    if (!HasIntBase(t->dst->type))
        return 0;
    l = t->src->next;
    d = l->next;
    if (LoIsAlignedLoadCandidate(l) || LoIsAlignedLoadCandidate(d))
        return 0;
    if (!IsSymLeaf(l) || !IsSymLeaf(d))
        return 0;
    if (t->field_3c == 1 || t->field_3c == 2)
        return 0;
    if (tls_0.field_123f4 != 0)
        return 0;
    for (int i = 0; i < 3; ++i) {
        g_100060c4[i](t, &cost, 0);
        limit = g_10006140[tls_0.field_dd08 == 0];
        if (cost <= limit)
            return 1;
    }
    return 0;
}
