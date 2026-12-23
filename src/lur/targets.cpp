// Lowering passes over loops in lur.obj.
#include "lur.h"

struct tagSEC;
enum lurClassTag { LUR_CLASS_UNKNOWN = 0 };
enum SR_Action { SR_ACTION_UNKNOWN = 0 };

int __fastcall LurInvariantDst(tagLOOP *loop, Tuple *t);
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, Tuple *a, int b);
int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurIsLinearAddress(tagLOOP *loop, Tuple *t);
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurAddressExpressionIsLinear(tagLOOP *loop, Tuple *t, __int64 *q);
Tuple *__fastcall LurDeriveReduction(Tuple *t, tagLOOP *loop, Tuple **a, Tuple **b);
void __fastcall LurPushReduction(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop);
void __fastcall LurQualifyAssign(tagLOOP *loop, Tuple *t, tagBLOCK *block);
int __fastcall LurGenerateBlockMoves(tagLOOP *loop);
int __fastcall InDPStubProcessing();
void __fastcall LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t);
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);
int __fastcall DisamParseExpr(Tuple *t);
Tuple *__fastcall DisamFinalValue();
unsigned short __fastcall LurGetRotateOpcode(int a, int b);

// The compiler's globals are wrapped so their names match the public symbol table.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern __declspec(thread) int tls_efc4;
extern __declspec(thread) int tls_f058;

extern const unsigned char RegAttrib[];

struct tagSYM {
    char field_0[8];
    unsigned char kind;                            // 0x08
    unsigned char field_9;                         // 0x09
    unsigned char field_a;                         // 0x0a
    char field_b;
    struct SymClass { char field_0[0x10]; int field_10; } *symClass; // 0x0c
    char field_10[0x10];
    int number;                                    // 0x20
    char field_24[0x20];
    unsigned char field_44;                        // 0x44
};

// The block before `b` in the list.
static __forceinline tagBLOCK *PrevBlock(tagBLOCK *b)
{
    return *(tagBLOCK **)b;
}

// @ 0x1004b070 open  other: the kind dispatch and the two invariant helpers are reproduced, but the rare-block layout and register choices differ
int __fastcall LurInvariantSrc(tagLOOP *loop, Tuple *t)
{
    unsigned char kind = t->kind;
    int bit = 1 << kind;
    if (bit & 0x180)
        return 1;
    if (bit & 0x18)
        return 1;
    if ((bit & 0x60) || kind == 2) {
        if (t->operandFlags & 0x2100)
            return 0;
    }
    if (bit & 6) {
        if (!(kind == 1 && t->reg && t->reg->kind == kind && (RegAttrib[t->reg->number] & 4))) {
            Tuple *def = t->ud_link;
            if (def) {
                if ((def->field_14 & 3) == 1)
                    return 1;
                return LurInvariantDst(loop, def);
            }
        }
    }
    if (LurInvariantLeaf(loop, t, 0, 0))
        return 1;
    return 0;
}

// @ 0x10088870 open  other: the loop over blocks and the two helper calls are present, but the TLS flag and block order differ
int __fastcall LurPreferBlockMoveIntrinsics(tagLOOP *loop)
{
    tls_efc4 = 0;
    for (tagBLOCK *b = loop->header; b != PrevBlock(loop->latch); b = PrevBlock(b)) {
        for (Tuple *p = b->field_1c->next; p != b->field_20; p = p->next) {
            if (p->opcode == 0x510)
                LurQualifyAssign(loop, p, b);
        }
    }
    if (tls_efc4 && LurGenerateBlockMoves(loop))
        return 1;
    return 0;
}

// The unroll record written by LurCacheUnrollInfo. Offsets are read from its stores.
struct UnrollRecord {
    int tag;                                       // 0x0
    int threadId;                                  // 0x4
    int field_8;                                   // 0x8
    int field_c;                                   // 0xc
    int field_10;                                  // 0x10
    int field_14;                                  // 0x14
    unsigned q2;                                   // 0x18
    unsigned q3;                                   // 0x1c
    char field_20[4];                              // 0x20
    int field_24;                                  // 0x24
    int field_28;                                  // 0x28
    char field_2c[4];                              // 0x2c
    unsigned q1Low;                                // 0x30
    unsigned q1High;                               // 0x34
    char field_38[0x14];                           // 0x38
    Tuple *stride;                                 // 0x4c
};

// @ 0x10087170 open  other: the allocation and field stores are reproduced; the profile has placed the blocks differently
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, enum lurClassTag tag, int a, int b,
                                   __int64 q1, __int64 q2, __int64 q3, int c, int d, int e)
{
    UnrollRecord *lur = (UnrollRecord *)loop->lur;
    if (!lur) {
        // The unroll record is allocated from the compiler's own heap.
        extern void *__fastcall getmem(unsigned size, unsigned tag);
        lur = (UnrollRecord *)getmem(0x68, 0x16);
        loop->lur = (tagLUR *)lur;
        lur->field_14 = 0;
    }
    lur->q2 = (unsigned)q2;
    lur->q3 = (unsigned)q3;
    lur->field_24 = c;
    lur->field_28 = d;
    lur->field_c = e;
    lur->q1Low = (unsigned)q1;
    lur->field_8 = a;
    lur->q1High = (unsigned)(q1 >> 32);
    lur->field_10 = b;
    lur->tag = tag;
    extern __declspec(thread) int tls_ef70;
    lur->threadId = tls_ef70;
}

extern __declspec(thread) char tls_8[];
struct ThreadState { char field_0[0x123ec]; int field_123ec; };

// @ 0x10086940 open  other: the guard and the per-tuple rewrite call are reproduced, but the TLS test and block order differ
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop)
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    if (state->field_123ec || InDPStubProcessing())
        return;
    for (tagBLOCK *b = loop->header; b != PrevBlock(loop->latch); b = PrevBlock(b)) {
        if (((BlockNest *)b)->owner != loop)
            continue;
        Tuple *next;
        Tuple *last = b->field_20;
        for (Tuple *p = b->field_1c->next; p != last; p = next) {
            next = p->next;
            if ((p->flags & TUPLE_IS_INSTR) && p->opcode == 0x530)
                LurTryReplaceShiftByRotate(loop, p);
        }
    }
}

struct tagSEC {
    char field_0[8];
    Tuple *stride;                                 // 0x08
    char field_c[8];
    tagSEC *next;                                  // 0x14
};

static __forceinline void UnlinkStride(Tuple *t)
{
    Tuple *copy = t->next;
    if (copy->opcode == 0x510) {
        Tuple *s = copy->src;
        if (s) {
            do
                s = s->next;
            while (s);
            Tuple::Unlink(copy);
        }
    }
    Tuple::Unlink(t);
}

// @ 0x101731a0 exact
void __fastcall LurRemoveIvStride(tagLOOP *loop)
{
    for (tagSEC *sec = (tagSEC *)loop->field_44; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec))
            UnlinkStride(sec->stride);
    }
    if (loop->lur) {
        Tuple *stride = ((UnrollRecord *)loop->lur)->stride;
        if (stride)
            UnlinkStride(stride);
    }
}

// A linear term of a disambiguated address.
struct DisamTerm {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
};
struct DisamState {
    DisamTerm sum;                                 // 0xf300
    DisamTerm terms[16];                           // 0xf328
    int termCount;                                 // 0xf5a8
};
extern __declspec(thread) DisamState tls_f300;
extern __declspec(thread) Tuple *tls_dde8;

static __forceinline void ClearTerm(DisamTerm *t)
{
    t->field_8 = 0;
    t->field_c = 0;
    t->field_0 = 0;
    t->field_10 = 0;
    t->field_18 = 0;
    t->field_1c = 0;
    t->field_20 = 0;
}

// @ 0x101b1860 open  other: the TLS tables are cleared and the expression parsed, but the exact stores differ
Tuple *__fastcall DisamLinearizedLevelZero(Tuple *, unsigned)
{
    tls_f300.termCount = 0;
    for (DisamTerm *t = tls_f300.terms; t < &tls_f300.terms[16]; ++t)
        ClearTerm(t);
    ClearTerm(&tls_f300.sum);
    if (!DisamParseExpr(tls_dde8->ud_link))
        return 0;
    return DisamFinalValue();
}

// @ 0x10088a90 open  other: the reduction discovery loop is reproduced; the counter and block placement differ
int __fastcall LurReductionsPresent(tagLOOP *loop)
{
    int found = 0;
    Tuple *a, *b = 0;
    tagBLOCK *header = loop->header;
    for (Tuple *p = header->field_1c->next; p != header->field_20; p = p->next) {
        if (p->opcode == 0x529) {
            Tuple *r = LurDeriveReduction(p, loop, &a, &b);
            if (r) {
                LurPushReduction(r, a, b, loop);
                found = 1;
                if (++tls_f058 >= 0x20) {
                    found = 0;
                    break;
                }
            }
        }
    }
    return found;
}

// Whether an operand is a register or a symbol whose definitions the loop code can follow.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2) {
            tagSYM *sym = t->sym;
            if (sym->symClass->field_10 == 0) {
                if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) {
                    if (!(sym->field_9 & 2) || !(sym->field_a & 0x80))
                        return 1;
                }
            }
        }
    } else {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->field_44 & 4))
            return 1;
    }
    return 0;
}

// @ 0x101a8610 forced 0,1,14,15,16,17,18,19,21,20,2,3,4,8,9,10,5,6,7/11,12,13~
Tuple *__fastcall LurTempDefIsMoveCandidate(tagLOOP *loop, Tuple *def)
{
    Tuple *t = def->src;
    if (IsTracked(t)) {
        Tuple *link = t->ud_link;
        if (link) {
            Tuple *instr = link->ud_link;
            if (instr->opcode == 0x512) {
                Tuple *address = instr->src;
                if (address && address->kind == 6 && LurIsLinearAddress(loop, address))
                    return address;
            }
        }
    }
    return 0;
}

// @ 0x100896a0 open  other: the dispatch and the two helper calls are reproduced; the cold block is inline here
int __fastcall LurAddressExpressionOfOperandIsLinear(tagLOOP *loop, Tuple *t, __int64 *q)
{
    if (IsTracked(t)) {
        Tuple *def = t->ud_link;
        if (def) {
            def = def->ud_link;
            if (def && LurStillInLoop(loop, def))
                return LurAddressExpressionIsLinear(loop, def, q);
        }
    }
    *q = 0;
    return 1;
}

// LurInvariantDst (0x1004a570) is in lur/invariantdst.cpp (it uses the real RegAttrib word table).
