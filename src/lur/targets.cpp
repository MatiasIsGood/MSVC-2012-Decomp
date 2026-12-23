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
Tuple *__fastcall LurDeriveReduction(Tuple *t, Tuple *u, tagLOOP *loop, Tuple **a, Tuple **b);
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
extern "C" __declspec(thread) int tls_efc4;
extern "C" __declspec(thread) int tls_f058;
extern "C" __declspec(thread) char tls_f300[];
extern "C" __declspec(thread) char tls_f328[];
extern "C" __declspec(thread) char tls_f5a8[];

static const unsigned char RegAttrib[] = { 0 };

// @ 0x1004b070 open  other: the kind dispatch and the two invariant helpers are reproduced, but the rare-block layout and register choices differ
int __fastcall LurInvariantSrc(tagLOOP *loop, Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = 1u << kind;
    if ((mask & 0x180) || (mask & 0x18))
        return 0;
    if ((mask & 0x60) || kind == 2) {
        Tuple *s = t->ud_link;
        if (!s)
            return LurInvariantLeaf(loop, t, 0, 0) ? 1 : 0;
        if ((s->field_14 & 3) == 1)
            return 0;
        return LurInvariantDst(loop, s);
    }
    if (!(mask & 6)) {
        if ((int)t->block & 0x2100)
            return LurInvariantLeaf(loop, t, 0, 0) ? 1 : 0;
        return 0;
    }
    Tuple *r = (Tuple *)t->reg;
    if (r && r->kind == kind && (RegAttrib[*((int *)((char *)r + 0x20))] & 4)) {
        Tuple *src = r->src;
        if (!(RegAttrib[*((int *)((char *)src + 0x20))] & 4))
            return LurInvariantLeaf(loop, t, 0, 0) ? 1 : 0;
    }
    if ((int)t->block & 0x2100)
        return LurInvariantLeaf(loop, t, 0, 0) ? 1 : 0;
    return 0;
}

// @ 0x10088870 forced 0,9,1,2,3,10,11,4,5,6,8,7,12,13; shrinkwrap off; counts entry=1000 fill; speed off
int __fastcall LurPreferBlockMoveIntrinsics(tagLOOP *loop)
{
    tls_efc4 = 0;
    tagBLOCK *b = loop->header;
    while (b != *(tagBLOCK **)((char *)loop->latch)) {
        Tuple *p = b->field_1c->next;
        while (p != b->field_20) {
            if (p->opcode == 0x510)
                LurQualifyAssign(loop, p, b);
            p = p->next;
        }
        b = *(tagBLOCK **)b;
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

// @ 0x10086940 open  other: the guard and the per-tuple rewrite call are reproduced, but the TLS test and block order differ
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop)
{
    if (tls_efc4 || InDPStubProcessing())
        return;
    tagBLOCK *b = loop->header;
    while (b != *(tagBLOCK **)((char *)loop->latch)) {
        Tuple *p = b->field_1c->next;
        while (p != b->field_20) {
            if ((p->flags & TUPLE_IS_INSTR) && p->opcode != 0x530) {
                if (Tuple::FindBlock(p) == b)
                    LurTryReplaceShiftByRotate(loop, p);
            }
            p = p->next;
        }
        b = *(tagBLOCK **)b;
    }
}

// @ 0x101731a0 open  other: both secondary-IV chains are walked, but the prologue and block order differ
void __fastcall LurRemoveIvStride(tagLOOP *loop)
{
    tagSEC *sec = (tagSEC *)loop->field_44;
    while (sec) {
        if (LurCanRenameSecondaryIV(sec)) {
            Tuple *instr = *(Tuple **)((char *)sec + 8);
            Tuple *next = instr->prev;
            if (next->opcode == 0x510) {
                Tuple *u = next->src;
                if (u && u->dst && !u->dst->next) {
                    Tuple::Unlink(u);
                    Tuple::Unlink(instr);
                }
            }
        }
        sec = *(tagSEC **)((char *)sec + 0x14);
    }
    sec = (tagSEC *)loop->lur;
    while (sec) {
        tagBLOCK *block = *(tagBLOCK **)((char *)sec + 0x4c);
        if (block) {
            Tuple *instr = block->field_8;
            if (instr->opcode == 0x510) {
                Tuple *u = instr->src;
                if (u && u->dst && !u->dst->next) {
                    Tuple::Unlink(u);
                    Tuple::Unlink(instr);
                }
            }
        }
        sec = *(tagSEC **)((char *)sec + 4);
    }
}

// @ 0x101b1860 open  other: the TLS tables are cleared and the expression parsed, but the exact stores differ
Tuple *__fastcall DisamLinearizedLevelZero(Tuple *t, unsigned level)
{
    (void)level;
    char *base = tls_f328;
    char *end = tls_f5a8;
    *(int *)end = 0;
    while (base < end) {
        *(int *)(base + 8) = 0;
        *(int *)(base + 0xc) = 0;
        *(int *)base = 0;
        *(int *)(base + 0x10) = 0;
        *(int *)(base + 0x18) = 0;
        *(int *)(base + 0x1c) = 0;
        *(int *)(base + 0x20) = 0;
        base += 0x28;
    }
    *(int *)(tls_f328 - 0x20) = 0;
    *(int *)(tls_f328 - 0x1c) = 0;
    *(int *)(tls_f328 - 0x28) = 0;
    *(int *)(tls_f328 - 0x10) = 0;
    *(int *)(tls_f328 - 8) = 0;
    *(int *)(tls_f328 - 4) = 0;
    *(int *)tls_f328 = 0;
    if (!DisamParseExpr(t))
        return DisamFinalValue();
    return 0;
}

// @ 0x10088a90 open  other: the reduction discovery loop is reproduced; the counter and block placement differ
int __fastcall LurReductionsPresent(tagLOOP *loop)
{
    int found = 0;
    tagBLOCK *header = loop->header;
    Tuple *p = header->field_1c->next;
    while (p != header->field_20) {
        if (p->opcode == 0x529) {
            Tuple *a = 0, *b = 0;
            Tuple *r = LurDeriveReduction(p, 0, loop, &a, &b);
            if (!r)
                continue;
            LurPushReduction(r, a, b, loop);
            ++tls_f058;
            if (tls_f058 >= 0x20)
                tls_f058 = 0;
            found = 1;
        }
        p = p->next;
    }
    return found;
}

// @ 0x101a8610 open  other: the NoCodeGenPass guard and kind dispatch are reproduced; the cold block is inline here
Tuple *__fastcall LurTempDefIsMoveCandidate(tagLOOP *loop, Tuple *def)
{
    Tuple *t = def->src;
    unsigned char kind = t->kind;
    bool linear = NoCodeGenPass.value && (kind == 1 ||
        (kind == 2 && !(RegAttrib[*((int *)((char *)t->dst + 0x20))] & 4)));
    if (linear) {
        Tuple *a = t->ud_link;
        if (!a || a->opcode != 0x512)
            return 0;
        Tuple *b = a->src;
        if (!b || b->kind != 6)
            return 0;
        if (!LurIsLinearAddress(loop, b))
            return 0;
        return b;
    }
    if (kind == 2) {
        Tuple *s = (Tuple *)t->sym;
        if (s->type.bits && s->kind != 3 && s->kind != 4 && s->kind != 5 && s->kind != 6)
            return 0;
        return def;
    }
    return 0;
}

// @ 0x100896a0 open  other: the dispatch and the two helper calls are reproduced; the cold block is inline here
int __fastcall LurAddressExpressionOfOperandIsLinear(tagLOOP *loop, Tuple *t, __int64 *q)
{
    unsigned char kind = t->kind;
    if (NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2 && !(RegAttrib[*((int *)((char *)t->sym + 0x20))] & 4))
            return 1;
        return 0;
    }
    if (kind == 1)
        return 1;
    if (kind == 2) {
        Tuple *s = (Tuple *)t->sym;
        if (s->type.bits)
            return 0;
        if (s->kind == 4 && (s->flags & 2))
            return 0;
        if ((s->condition & 0x80))
            return 0;
        Tuple *a = t->ud_link;
        if (!a)
            return 0;
        a = a->ud_link;
        if (!a || !LurStillInLoop(loop, a))
            return 0;
        return LurAddressExpressionIsLinear(loop, a, q);
    }
    if (kind == 3 || kind == 5 || kind == 6)
        return 1;
    *q = 0;
    *(q + 1) = 0;
    return 1;
}

// @ 0x1004b920 open  other: both the plain-instruction and intrinsic paths are reproduced; the argument setup differs
Tuple *__fastcall LurStrengthReductionNewInstr(Tuple *base, TupleType type, enum SR_Action action)
{
    int opcode = base->opcode;
    if (!type.bits) {
        static void (__fastcall *const nothing)(Tuple *, Tuple *) = 0;
        return Tuple::MakeInstr(opcode, type, nothing, base);
    }
    if (opcode == 0x529 || opcode == 0x510) {
        int rot = LurGetRotateOpcode(*(int *)((char *)base + 0x28),
                                     *(int *)((char *)base + 0x2c));
        return Tuple::MakeIntrinsic((unsigned short)rot, type, (Tuple *)action, 0, 0);
    }
    (void)action;
    return 0;
}

// LurInvariantDst (0x1004a570) is in lur/invariantdst.cpp (it uses the real RegAttrib word table).
