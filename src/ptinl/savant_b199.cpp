// Functions of ptinl.obj, bp.obj and optimize.obj: the benefit of a partial inline,
// Pogo's post-dominator sets, and the push-down of a length-changing convert.
enum tagMEMPOOL { Pool0, MEMPOOL_ONE, POOL_TWO };

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple;

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;               // +0x0c
    char field_10[8];
    Tuple *definition;          // +0x18
    char field_1c[0xc];
    long offset;                // +0x28
};

class Tuple {
public:
    void *vtable;               // +0x00
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;      // +0x0e
    unsigned char condition;    // +0x0f
    TupleType type;             // +0x10
    int field_14;               // +0x14
    int field_18;               // +0x18
    int field_1c;               // +0x1c
    unsigned short line;        // +0x20
    unsigned short field_22;    // +0x22
    union {
        tagSYM *sym;            // +0x24 of a leaf
        unsigned char field_24; // +0x24 of an instruction
    };
    int field_28;               // +0x28
    int field_2c;               // +0x2c
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34
    int field_38;               // +0x38

    static void DetachInstrMemRefRegs(Tuple *t);
};

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *t, TupleType type);

enum {
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OP_CONDSET = 0x552,
};

#define IS_LEAF(t) ((1 << (t)->kind) & 0xffe)

// The compiler's thread-local state (thread offset 0 in this file's link). The fields are the
// ones these functions read: the post-dominator set array and block count of bp.obj, and the
// optimizer's "tree changed" flag at 0xf6ec.
struct tagBV;
struct ThreadState {
    char field_0[0xb9c0];
    tagBV **postDoms;           // 0xb9c0
    char field_b9c4[0xdc50 - 0xb9c4];
    unsigned long blockCount;   // 0xdc50
    char field_dc54[0xeaec - 0xdc54];
    int field_eaec;             // 0xeaec
    int field_eaf0;             // 0xeaf0
    char field_eaf4[0xeb34 - 0xeaf4];
    int field_eb34;             // 0xeb34
    int field_eb38;             // 0xeb38
    char field_eb3c[0xeb44 - 0xeb3c];
    int field_eb44;             // 0xeb44
    int field_eb48;             // 0xeb48
    int field_eb4c;             // 0xeb4c
    char field_eb50[0xeb60 - 0xeb50];
    int field_eb60;             // 0xeb60
    char field_eb64[0xf6ec - 0xeb64];
    int treeChanged;            // 0xf6ec
    char field_f6f0[0x1073c - 0xf6f0];
    int field_1073c;            // 0x1073c
};
__declspec(thread) ThreadState tls_0;
#define TREE_CHANGED (tls_0.treeChanged)

// @ 0x10170d30 open 88% regalloc: the original keeps t in ebx and the old type in esi; this build swaps them and spills one value fewer (a 0x10 frame against 0x18)
Tuple *__fastcall OptPushLengthConvert(Tuple *t, Tuple *parent, int force)
{
    if (t->opcode != OPCONVERT)
        return t;
    TupleType type = t->type;
    Tuple *src = t->src;
    TupleType srcType = src->type;
    unsigned short srcSize = srcType.bits & 0xfff;
    unsigned short dstSize = type.bits & 0xfff;
    if (dstSize <= srcSize)
        return t;
    unsigned srcBase = srcType.BaseType();
    unsigned dstBase = type.BaseType();
    if (!((1 << srcBase) & 0x1e) || !((1 << dstBase) & 0x1e) || dstSize > 8)
        return t;
    TupleType newType;
    newType.bits = (srcBase << 12) | dstSize;
    unsigned long op = src->opcode;
    if (op == OPNEG || (op > 0x52b && op <= OPMUL)) {
        if (!force)
            return t;
        if (srcBase != 1)
            return t;
        if (dstBase != srcBase)
            return t;
        if (srcSize != 4)
            return t;
        if (src->field_38 & srcBase)
            return t;
    } else if (op <= 0x52b) {
        return t;
    } else {
        if (op <= OPSHL)
            return t;
        if (op > OPXOR) {
            if (op == OPSHR) {
                if (srcBase == 1 && dstBase == 2)
                    return t;
            } else if (op == OP_CONDSET) {
                Tuple *a = src->src->next;
                if (a->kind != 7 || a->next->kind != 7)
                    return t;
            } else {
                return t;
            }
        }
    }
    if (dstSize == 2)
        return t;
    t = OptLiftSrc(t, parent);
    Tuple *result = t;
    t->type = newType;
    OptChangeDstType(t->dst, newType);
    if (!TupleType::EquivType(newType, type)) {
        result = OptInsertConvert(t, parent, type);
        if (!IS_LEAF(result)) {
            Tuple::DetachInstrMemRefRegs(result);
            result->field_24 = 2;
        }
    }
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (t->opcode == OP_CONDSET && s == t->src)
            continue;
        Tuple *c = OptInsertConvert(s, t, newType);
        if (!IS_LEAF(c)) {
            Tuple::DetachInstrMemRefRegs(c);
            c->field_24 = 2;
        }
    }
    TREE_CHANGED = 1;
    return result;
}

// ---------------------------------------------------------------------------
// PogoFindPostDominators (bp.obj): post-dominator sets of a flowgraph, one bit
// vector per block, iterated from the exit block backwards.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];


struct tagBV {
    BitWord *words;
    int pool : 8;
    unsigned bitCount : 24;
};

struct tagARC {
    tagARC *nextOut;                 // +0
    void *field_4;
    void *field_8;
    struct tagBLOCK *destination;    // +0xc
};

struct tagBLOCK {
    tagBLOCK *next;                  // +0
    tagBLOCK *prev;                  // +4
    void *field_8;                   // +8
    tagARC *outgoing;                // +0xc
    char field_10[0xc];
    Tuple *field_1c;                 // +0x1c
    Tuple *field_20;                 // +0x20
    char field_24[0x7c];
    tagBV *bv_a0;                    // +0xa0
    char field_a4[4];
    tagBV *bv_a8;                    // +0xa8
    char field_ac[0xc];
    int number;                      // +0xb8
    char field_bc[0x14];
    __int64 field_d0;                // +0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;            // +8
};

tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall FbvSetAll(tagBV *bv, unsigned long bits);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall BvFreePbv(tagBV *bv);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline void setAllBits(tagBV *bv, unsigned long bits)
{
    BitWord *w = bv->words;
    unsigned count = (bits + 63) >> 6;
    unsigned base = 0;
    if (--count) {
        w[0] = ~(BitWord)0;
        BitWord *d = w + 1, *s = w;
        for (unsigned i = 0; i < count; ++i)
            *d++ = *s++;
        w += count + 1;
        base = (count + 1) << 6;
    }
    unsigned rem = bits - base;
    if (rem == 64)
        *w = ~(BitWord)0;
    else if (rem) {
        for (unsigned i = 0; i < rem; ++i) {
            unsigned bit = (i + base) & 63;
            w[0] |= BIT_masks[bit];
        }
    }
}

static __forceinline void andBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out &= *in;
        ++out;
        ++in;
    } while (--count);
}

static __forceinline void setBit(tagBV *bv, unsigned long bit)
{
    BitWord *w = bv->words;
    w[bit >> 6] |= BIT_masks[bit & 63];
}

static __forceinline int equalBits(const tagBV *a, const tagBV *b)
{
    unsigned ca = a->bitCount, cb = b->bitCount;
    if (ca != cb)
        return 0;
    unsigned n = (ca + 63) >> 6;
    const BitWord *wa = a->words, *wb = b->words;
    for (unsigned i = 0; i < n; ++i)
        if (wa[i] != wb[i])
            return 0;
    return 1;
}

static __forceinline void copyBits(tagBV *dst, const tagBV *src)
{
    BitWord *out = dst->words;
    unsigned count = (src->bitCount + 63) >> 6;
    BitWord *in = src->words;
    do {
        *out++ = *in++;
    } while (--count);
}

// @ 0x1006f2d0 open 81% regalloc: the thread-state pointer and func swap registers (ebx/esi), so the prologue and every TLS reload differ; the variable-size fill of setAllBits stays a copy loop, not rep movsd
void __fastcall PogoFindPostDominators(tagFUNC *func)
{
    ThreadState *tls = &tls_0;
    __assume(tls != 0);
    unsigned long bits = tls->blockCount;
    tls->postDoms = (tagBV **)getmem(8, bits * 4);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagBV *bv = BvAllocPbv(POOL_TWO);
        bv->bitCount = bits;
        bv->words = (BitWord *)getmem(2, ((bits + 63) >> 6) * 8);
        bv->pool = POOL_TWO;
        tls->postDoms[b->number] = bv;
        if (b->outgoing)
            FbvSetAll(tls->postDoms[b->number], bits);
        else
            FbvSetBit(tls->postDoms[b->number], b->number);
    }

    tagBV *scratch = FbvCreate(POOL_TWO, bits);
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->last; b; b = b->prev) {
            if (!b->outgoing)
                continue;
            setAllBits(scratch, bits);
            for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut)
                andBits(scratch, tls->postDoms[arc->destination->number]);
            setBit(scratch, b->number);
            if (!equalBits(scratch, tls->postDoms[b->number])) {
                copyBits(tls->postDoms[b->number], scratch);
                changed = 1;
            }
        }
    } while (changed);

    BvFreePbv(scratch);
}

// ---------------------------------------------------------------------------
// PtInlComputeBenefit (ptinl.obj): the inlining benefit of every call site
// whose callee is a partial-inline candidate, weighted by the profile counts.

struct tagNODEDATA {
    tagBV *params;          // 0x00: the parameters of the call, as a bit vector
    int *weights;           // 0x04: one weight per parameter
    int field_8;            // 0x08
    int field_c;            // 0x0c
    __int64 field_10;       // 0x10
    __int64 field_18;       // 0x18
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9a];
    tagNODEDATA *field_9a;   // 0x9a
    char field_9e[0x51];
    unsigned char field_ef; // 0xef
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned field_3b;      // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node; // 0x58
    char field_5c[0x32];
    int field_8e;           // 0x8e
    char field_92[0x5d];
    unsigned char field_ef; // 0xef
};
#pragma pack(pop)

struct tagINLSAVINGS {
    int field_0;            // 0x00
    int field_4;            // 0x04
    int field_8;            // 0x08
    int field_c;            // 0x0c
    int field_10;           // 0x10
    int field_14;           // 0x14
    int field_18;           // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

void __fastcall BpComputeFlowgraphProbabilities(tagFUNC *func);
void __fastcall BpComputeFrequencies(tagFUNC *func);
tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *sym);
tagINLSAVINGS *__fastcall InlBenefit(tagCALLGRAPHNODE *node, Tuple *call, tagFUNC *func, int pogo);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
int __fastcall WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);

// @ 0x100825e0 open 81% regalloc: the thread-state pointer, call symbol and tuple swap registers and the frame is 4 bytes smaller; the walk of the parameter list over the call operands follows the disassembly but is not proven
void __fastcall PtInlComputeBenefit(tagFUNC *func)
{
    if (tls_0.field_1073c == 0) {
        BpComputeFlowgraphProbabilities(func);
        BpComputeFrequencies(func);
    }
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *t = block->field_1c->next; t != block->field_20; t = t->next) {
            if (!(t->flags & 1) || t->kind != 0xe)
                continue;
            tagSYMBOL *sym = GetCallFeSym(t);
            if (!sym || !((sym->field_3b >> 0xf) & 1) || !SSGetEEAlwaysPartialInline(sym))
                continue;
            tagCALLGRAPHNODE *node = sym->node;
            tagNODEDATA *data = node->field_9a;
            tagINLSAVINGS *sav = InlBenefit(node, t, (tagFUNC *)sym, 0);
            int index = 0;
            int v28 = sav->field_14;
            int v24 = sav->field_18;
            int v20 = sav->field_1c;
            int vC = sav->field_c;
            int v8 = sav->field_0;
            int v2c = data->field_8;
            int k = node->field_ef ? node->field_ef : 1;
            Tuple *src = t->src->next;
            tagSBVNEXTPOS pos;
            unsigned param;
            for (param = SbvNextEx(data->params, &pos); param != (unsigned)-1;
                 param = SbvNextEx(0, &pos)) {
                unsigned char isConst;
                if (WpaWpaParamIsConst(param + 1, sym, &isConst)) {
                    v2c -= tls_0.field_eb34;
                    continue;
                }
                while (index != (int)param) {
                    src = src->next;
                    ++index;
                    if (!src || !((1 << src->kind) & 6) || !src->sym->definition)
                        break;
                    unsigned op = src->sym->definition->opcode;
                    if (op != 0x50d && op != 0x524)
                        break;
                }
                if (!src || !((1 << src->kind) & 6) || !src->sym->definition)
                    break;
                if (src->sym->definition->opcode != 0x50d && src->sym->definition->opcode != 0x524)
                    break;
                Tuple *d = src->sym->definition->src;
                if (d->kind == 3)
                    --v24;
                else if (d->kind == 4)
                    --v28;
                else if (d->kind <= 8)
                    --v20;
                v8 += data->weights[param];
                vC += tls_0.field_eb34 - tls_0.field_eb38;
            }
            __int64 w = ((__int64)tls_0.field_eb60 * sav->field_20 * k
                         + (__int64)tls_0.field_eaf0 * sav->field_10
                         + (__int64)tls_0.field_eaec * sav->field_4
                         + (__int64)tls_0.field_eb44 * v20
                         + (__int64)tls_0.field_eb4c * v28)
                        + (__int64)tls_0.field_eb48 * v24
                        + (((__int64)vC << 32) + v8);
            __int64 x = w + ((__int64)50000000 - data->field_10) * 20 / 100000000;
            x -= data->field_8;
            if (x > 0 && sym->field_8e > 0x28)
                x = x / (sym->field_8e - 0x28);
            data->field_18 += x * block->field_d0;
        }
    }
}
