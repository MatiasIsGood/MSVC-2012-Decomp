// PpSsaForwardHighZero: forward the "high bits are zero" knowledge of an SSA
// definition into the shift that consumes it.

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
};
struct tagSYM {
    char pad[8];
    unsigned char opcode;           // +8
    char pad2[3];
    RegInfo *info;                  // +0xc
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    union {                         // 0x10
        unsigned typeBits;          //   the whole type word
        unsigned short typeSize;    //   its low half
        struct { unsigned short type; unsigned short field_12; };
    };
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    unsigned field_1c;              // 0x1c  low bits: a width
    unsigned field_20;              // 0x20
    unsigned field_24;              // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned field_38;              // 0x38
};

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern __declspec(thread) int tls_1073c;
extern const unsigned char RegAttrib[];

void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
unsigned __fastcall MapOpcode(unsigned op);
int __fastcall CmpLeafs(Tuple *a, Tuple *b);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
void __fastcall RemoveDst(Tuple *t, Tuple *dst);
void __fastcall ReplaceSrc(Tuple *t, Tuple *src);

extern "C" unsigned __int64 __cdecl aullshr(unsigned __int64 v, unsigned char n);
extern "C" __int64 __cdecl allshl(__int64 v, unsigned char n);

static __forceinline SsaDefUses *UsesOf(Tuple *t)
{
    return (SsaDefUses *)((char *)tls_114cc + (t->field_14 >> 2) * 0xc);
}

// 1 when d is a register operand (or another operand kind 5/6) that may be rewritten
static __forceinline int IsRegKind(Tuple *d)
{
    unsigned k = d->kind;
    if (((1u << k) & 6) == 0)
        return 0;
    if (k != 1)
        return 1;
    tagSYM *r = (tagSYM *)d->field_28;
    if (!r || r->opcode != k)
        return 0;
    if (RegAttrib[r->info->number * 4] & 4)
        return 0;
    if (!d->prev)
        return 0;
    return 1;
}

// the bits of the value that survive both operand widths
static __forceinline unsigned long long TypeMask(unsigned srcType, unsigned dstType)
{
    unsigned long long m = (unsigned long long)-1;
    m = aullshr(m, (unsigned char)(0x40 - (dstType - srcType) * 8));
    return (unsigned long long)allshl((__int64)m, (unsigned char)(srcType * 8));
}

static __forceinline int MaskCovers(unsigned long long m, unsigned lo, unsigned hi)
{
    return ((lo & (unsigned)m) | (hi & (unsigned)(m >> 32))) != 0;
}

// @ 0x10077a30 open 73% other: the two rewrite paths and the mask check are reconstructed; the cold decision tree (the 0x60-class checks, the second-chance path) is not reproduced
int __fastcall PpSsaForwardHighZero(Tuple *t, Tuple **out)
{
    int result = 0;

    unsigned baseType = (t->typeBits >> 12) & 0x1f;
    if (((1u << baseType) & 0x1e) == 0)
        return 0;
    if (tls_1073c == 1)
        return 0;
    if (t->opcode < 0x160)
        return 0;
    if (t->opcode > 0x162)
        return 0;

    Tuple *src = t->src;
    Tuple *dst = t->dst;
    unsigned srcType = src->typeSize & 0xfff;
    unsigned dstType = dst->typeSize & 0xfff;

    unsigned long long m = TypeMask(srcType, dstType);
    unsigned lo = ~(unsigned)m;
    unsigned hi = ~(unsigned)(m >> 32);

    SsaDefUses *set = UsesOf(dst);
    for (unsigned i = 0; i < set->count; i++) {
        Tuple *use = set->list[i].use;
        if (use->opcode == 0x114) {
            Tuple *s = use->src;
            if (s->opcode != 0x501)
                continue;
            if (s->src != 0 || s->field_38 != 0)
                continue;
            if (CmpLeafs(s->dst, dst) != 0)
                continue;
            unsigned width = s->field_1c & 0xf;
            if (width == 0)
                continue;
            Tuple *d = use->dst;
            if (!IsRegKind(d))
                continue;
            if (UsesOf(d)->count != 1)
                continue;
            if (UsesOf(d)->list[0].use->opcode != 0x28a)
                continue;
            Tuple *x = (Tuple *)UsesOf(d)->list[0].use->src->next;
            if (d->kind != 1) {
                // a symbol operand: the shift amount is a signed constant, the
                // mask only has to cover its low bits
                if (x->kind != 7)
                    continue;
                if (x->field_2c > 0)
                    continue;
                if (x->field_2c == 0) {
                    if (x->field_28 > (int)width)
                        continue;
                    width = x->field_28;
                }
            } else {
                if (x->kind != 7)
                    continue;
                if (x->field_28 != (int)width)
                    continue;
            }
            if (UsesOf(x)->count != 0)
                continue;
            m = TypeMask(srcType, dstType);
            if (MaskCovers(m, lo, hi))
                continue;
            *out = (Tuple *)t->field_2c;
            result = 1;
            SsaRemoveAllUses(use);
            use->opcode = MapOpcode(0x13b);
            RemoveSrc(use, (Tuple *)use->src->next);
            RemoveDst(use, (Tuple *)use->dst->next);
            SsaAddAllUses(use);
            if (d->kind != 1) {
                SsaRemoveAllUses(d);
                d->opcode = MapOpcode(0x13b);
                ReplaceSrc(d, (Tuple *)d->src->next);
                SsaAddAllUses(d);
            }
        } else if (use->opcode == 0x288) {
            Tuple *s = use->src;
            if (s->opcode != 0x501)
                continue;
            if (s->src != 0 || s->field_38 != 0)
                continue;
            if (CmpLeafs(s->dst, dst) != 0)
                continue;
            unsigned width = s->field_1c & 0xf;
            if (width == 0)
                continue;
            Tuple *d = use->dst;
            if (!IsRegKind(d))
                continue;
            if (UsesOf(d)->count != 1)
                continue;
            if (UsesOf(d)->list[0].use->opcode != 0x28a)
                continue;
            Tuple *x = (Tuple *)s->next;
            if (x->kind != 7)
                continue;
            if (x->field_28 > 0)
                continue;
            if (x->field_28 > (int)width)
                continue;
            if (UsesOf(x)->count != 0)
                continue;
            m = TypeMask(srcType, dstType);
            if (MaskCovers(m, lo, hi))
                continue;
            *out = (Tuple *)t->field_2c;
            result = 1;
            SsaRemoveAllUses(use);
            use->opcode = MapOpcode(0x13b);
            RemoveSrc(use, (Tuple *)use->src->next);
            RemoveDst(use, (Tuple *)use->dst->next);
            SsaAddAllUses(use);
            SsaRemoveAllUses(d);
            d->opcode = MapOpcode(0x13b);
            ReplaceSrc(d, (Tuple *)d->src->next);
            SsaAddAllUses(d);
        }
    }
    return result;
}

