// The CleanSSA local-information pass.  Reconstructed from the disassembly of
// ssapeepscommon.obj.
#include "tuple.h"
#include <intrin.h>

#pragma intrinsic(_BitScanForward)

struct tagFUNC;

// A node of a sparse bit vector, and the cursor SbvNextEx iterates it with.
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

// A basic block, as the SSA peepholes walk it.
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *nextBlock;            // 0x04
    char pad_8[0x14];
    Tuple *field_1c;                // 0x1c: tuple list head (a sentinel)
    Tuple *field_20;                // 0x20: last tuple
    char pad_24[0xb8 - 0x24];
    unsigned number;                // 0xb8
};

struct tagFUNC { char pad[8]; tagBLOCK **blocks; };

// The register class information a register symbol points at.
struct RegInfo { char pad[0x20]; unsigned number; };

// A register symbol, as far as the CleanSSA sets read it.  Tuple.h sees it
// only as an opaque tagSYM; the register table stores them in 0x64-byte slots.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    RegInfo *field_c;               // 0x0c
    char pad_10[0x10];
    unsigned number;                // 0x20
    char pad_24[0x64 - 0x24];
};

struct tagBV {
    union {
        unsigned __int64 *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    char field_4;
    char field_5[3];
};

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];
extern const unsigned __int64 g_100013b4[];
extern const unsigned __int64 g_100011b4[];

extern __declspec(thread) Tuple **tls_11cc8;
extern __declspec(thread) tagBV *tls_11ccc;
extern __declspec(thread) int tls_11cd4[];
extern __declspec(thread) unsigned *tls_12254[33];
extern __declspec(thread) tagSYM tls_113f4[];

// The flat bit-vector test, as the compiler's own header inlines it.
static __forceinline unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// The continuation of SbvNextEx when the caller passes no new vector: the
// compiler expands this call inline in the original.
static __forceinline unsigned long SbvNextRest(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned __int64 bits = pos->remaining;
    unsigned long high = (unsigned long)(bits >> 32);
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = high;
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + (bit + base);
    unsigned __int64 keep = BIT_clear_masks[index & 63];
    low &= (unsigned long)keep;
    high &= (unsigned long)(keep >> 32);
    pos->remaining = ((unsigned __int64)high << 32) | low;
    return index;
}

void __fastcall CleanSsaMdUpdateSets(Tuple *);

static __forceinline bool IsReg12(unsigned char k) { return ((1u << k) & 0x6) != 0; }
static __forceinline bool IsReg56(unsigned char k) { return ((1u << k) & 0x60) != 0; }
static __forceinline bool IsRegMem(unsigned char k) { return ((1u << k) & 0x66) != 0; }

// @ 0x100671c0 open 66% regalloc: block lives in esi where the original keeps it in edi, the 33-set clear loop is not unrolled by three, and the +8 thread-state base of the operand-table store is not reproduced
void __fastcall CleanSsaCollectLocalInfo(tagFUNC *func)
{
    tagBLOCK *block = *func->blocks;
    if (!block)
        return;
    while (block) {
        unsigned blockId = block->number;
        for (Tuple *t = block->field_1c->next; t != block->field_20; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            CleanSsaMdUpdateSets(t);
            if ((t->kind == 0x14 && t->opcode != 0x577) || t->opcode == 0x548) {
                for (unsigned i = 0; i < 33; ++i)
                    tls_12254[i][blockId] = -1;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                int k = op->kind;
                if (((1 << k) & 6) || ((1 << k) & 0x60)) {
                    if (!(k == 1 && op->reg && op->reg->kind == k &&
                          (RegAttrib[op->reg->number] & 4))) {
                        if (op->prev)
                            tls_11cc8[(unsigned)op->field_14 >> 2] = op;
                    }
                }
                if (op->kind == 1 && op->reg && op->reg->kind == 1 &&
                    FbvTestBit(tls_11ccc, op->reg->field_c->number)) {
                    int n = tls_11cd4[op->reg->field_c->number];
                    if (((1 << k) & 0x66) &&
                        !(k == 1 && op->reg && op->reg->kind == k &&
                          (RegAttrib[op->reg->number] & 4)) &&
                        op->prev) {
                        tls_12254[n][blockId] = (unsigned)op->field_14 >> 2;
                    } else {
                        tls_12254[n][blockId] = -1;
                    }
                } else if (k == 0xa) {
                    tagSBVNEXTPOS pos;
                    for (unsigned idx = SbvNextEx((tagBV *)op->field_24, &pos); idx != -1;
                         idx = SbvNextRest(&pos)) {
                        unsigned n1 = tls_113f4[idx].field_c->number;
                        unsigned n2 = tls_113f4[n1].field_c->number;
                        if (n2 < 0x160 && FbvTestBit(tls_11ccc, n2))
                            tls_12254[tls_11cd4[n1]][blockId] = -1;
                    }
                }
            }
        }
        block = block->next;
    }
}

extern __declspec(thread) unsigned *tls_122d8[33];

int __fastcall CleanSsaMdIsRedundantLoad(Tuple *, int *);
int __fastcall CleanSsaMdSubstConst(Tuple *, Tuple *, int *);
int __fastcall CleanSsaMdSubstMem(Tuple *, Tuple *, int *);

// The CleanSSA optimisation pass: per block, copy the reaching sets into a
// local table, let the tuple rewrites update it, and write the definitions of
// every destination operand back into it.
// @ 0x1013ebb0 open 61% regalloc: frame 0xb4 vs 0xb0 (the original keeps the local set table addressable differently), and the tuple loop and set-copy order differ
void __fastcall CleanSsaOpt(tagFUNC *func)
{
    tagBLOCK *block = *func->blocks;
    if (!block)
        return;
    for (; block; block = block->next) {
        int local[33];
        for (unsigned i = 0; i < 33; ++i)
            local[i] = (int)tls_122d8[i][block->number];
        for (Tuple *t = block->field_1c->next; t != block->field_20; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            switch (t->opcode) {
            case 0x529:
            case 0x52a:
                break;
            default:
                if (!CleanSsaMdIsRedundantLoad(t, local)) {
                    for (Tuple *src = t->src; src; src = src->next) {
                        if (src->kind == 7) {
                            if (CleanSsaMdSubstConst(t, src, local))
                                break;
                        } else if (src->kind == 2) {
                            if (CleanSsaMdSubstMem(t, src, local))
                                break;
                        }
                    }
                }
                break;
            }
            if ((t->kind == 0x14 && t->opcode != 0x577) || t->opcode == 0x548) {
                for (unsigned i = 0; i < 33; ++i)
                    local[i] = -1;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                unsigned char k = op->kind;
                if (op->kind == 1 && op->reg && op->reg->kind == 1 &&
                    FbvTestBit(tls_11ccc, op->reg->field_c->number)) {
                    int n = tls_11cd4[op->reg->field_c->number];
                    if (((1 << k) & 0x66) &&
                        !(k == 1 && op->reg && op->reg->kind == k &&
                          (RegAttrib[op->reg->number] & 4)) &&
                        op->prev) {
                        local[n] = (unsigned)op->field_14 >> 2;
                    } else {
                        local[n] = -1;
                    }
                } else if (k == 0xa) {
                    tagSBVNEXTPOS pos;
                    for (unsigned idx = SbvNextEx((tagBV *)op->field_24, &pos); idx != -1;
                         idx = SbvNextRest(&pos)) {
                        unsigned n1 = tls_113f4[idx].field_c->number;
                        unsigned n2 = tls_113f4[n1].field_c->number;
                        if (n2 < 0x160 && FbvTestBit(tls_11ccc, n2))
                            local[tls_11cd4[n1]] = -1;
                    }
                }
            }
        }
    }
}

// ---- PpSsaStKillDead ----

struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };

struct KillTls {
    char pad_0[0xdc50];
    unsigned dc50;                  // number of symbols
    char pad_dc54[0xec1c - 0xdc54];
    void *field_ec1c;               // pairs array
    char pad_ec20[0xec48 - 0xec20];
    unsigned ec48;
    char pad_ec4c[0x11cc8 - 0xec4c];
    void *field_11cc8;
};
extern __declspec(thread) KillTls kill_tls;

tagBV *BvAllocPbv(unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned);
int __fastcall ItfIsOnlyStackSymPas(tagSYM *);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
int __fastcall SbvCmp(tagBV *, tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvFreeNode(void *);
void __fastcall SbvClrBit(tagBV *, unsigned);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
tagBV *__fastcall SbvAlloc(unsigned);
int __fastcall PpSsaIsTrackedIndir(Tuple *);
int __fastcall PpSsaDeadStoreWriteToSameMemCanUnkill(Tuple *);
int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);

// @ 0x100dd320 open 34% partial: the setup, the first block scan and the start of the merge are written; the SbvAlloc merge loops and the indir-compatibility search are missing
int __fastcall PpSsaStKillDead(tagFUNC *func, tagTUPLIST *list)
{
    tagTUPLIST *p = list;
    if (p) {
        while (p->next)
            p = p->next;
    }
    KillTls *tls = &kill_tls;
    unsigned n = tls->dc50;
    unsigned *arr0 = (unsigned *)alloca(n * 4);
    unsigned *arr1 = (unsigned *)alloca(n * 4);
    unsigned *arr2 = (unsigned *)alloca(n * 4);
    for (unsigned i = 0; i < tls->dc50; ++i) {
        tagBV *bv = BvAllocPbv(8);
        bv->field_4 = 8;
        arr0[i] = (unsigned)bv;
        bv = BvAllocPbv(8);
        bv->field_4 = 8;
        arr1[i] = (unsigned)bv;
        bv = BvAllocPbv(8);
        bv->field_4 = 8;
        arr2[i] = (unsigned)bv;
    }
    tagBV *bv1 = BvAllocPbv(8);
    bv1->field_4 = 8;
    tagBV *bv2 = BvAllocPbv(8);
    bv2->field_4 = 8;
    unsigned k = 0;
    for (p = list; p; p = p->next, ++k) {
        Tuple *t = p->tuple;
        tagSYM *reg = t->dst->reg;
        if (!ItfIsOnlyStackSymPas(reg))
            SbvSetBit(bv2, k);
    }
    for (tagBLOCK *block = func->blocks[0]; block; block = block->nextBlock) {
        SbvFreeList(bv1);
        Tuple *t = block->field_20->prev;
        for (; t != block->field_1c; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *op = t->dst; op; op = op->next) {
                if (op->kind == 6 && PpSsaIsTrackedIndir(op) &&
                    PpSsaDeadStoreWriteToSameMemCanUnkill(op))
                    break;
            }
            for (Tuple *op = t->src; op; op = op->next) {
                if (op->kind == 6 || op->kind == 2 || op->kind == 0xb)
                    break;
            }
        }
        SbvCopy((tagBV *)arr1[block->number], bv1);
    }
    for (tagBLOCK *block = func->blocks[0]; block; block = block->nextBlock) {
        for (tagTUPLIST *q = list; q; q = q->next) {
            tagBV *set = (tagBV *)arr0[((Tuple *)q->tuple)->block->number];
            SbvCopy(bv1, set);
            tagBV *other = (tagBV *)arr2[block->number];
            SbvOr(other, bv1);
            if (!SbvCmp(other, bv1))
                SbvTestBit(other, 0);
        }
    }
    return 0;
}
