// build: /O2
// globdf.obj: the live-out set at the bottom of a loop. A user variable that
// is live out of the loop-bottom block only because it is live at the loop
// head, is not aliased, is not live out of the loop and is touched in the loop
// only by plain copies of itself, is really dead at the bottom: it leaves the
// block's live-out and joins its dead-out.
// Ported from the 2005 compiler's globdf.c (globdf.obj), with the helpers the
// 2012 build inlines written out as statics.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

struct tagBV;
struct tagSBV;
struct tagSYM;
struct Tuple;
struct tagBLOCK;
struct tagLOOP;
struct tagSYMTAB;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
    char pad[3];
};

// SbvNextEx's cursor: one node and the bits left in it.
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};

struct tagSYM {
    char field_0[4];
    void *ssr;                      // +4
    char field_8[4];
    tagSYM *base;                   // +0xc equivalence class
    tagSYM *equivNext;              // +0x10
    char field_14[0xc];
    unsigned key;                   // +0x20
    unsigned size;                  // +0x24
    unsigned offset;                // +0x28
    char field_2c[0xe];
    unsigned short gflags;          // +0x3a
    char field_3c[0x28];
};

struct GdfEdge {
    GdfEdge *next;
    GdfEdge *nextPred;
    tagBLOCK *src;
};

struct tagBLOCK {
    tagBLOCK *next;                 // +0
    tagBLOCK *prev;                 // +4
    GdfEdge *preds;                 // +8
    GdfEdge *succs;                 // +0xc
    char field_10[0xc];
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
    tagBV *liveGen;                 // +0x24
    tagBV *liveKill;                // +0x28
    tagBV *liveIn;                  // +0x2c
    tagBV *liveOut;                 // +0x30
    tagBV *deadGen;                 // +0x34
    tagBV *deadKill;                // +0x38
    tagBV *deadIn;                  // +0x3c
    tagBV *deadOut;                 // +0x40
    char field_44[0x68];
    tagLOOP *loop;                  // +0xac
};

struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *tail;                 // +0x18
    char field_1c[8];
    void *blocks;                   // +0x24
    char field_28[0x24];
    int flags;                      // +0x4c
};

// A SYM is embedded in the key map: 32 slots per chunk, 0x64 bytes each.
struct SYMKEYCHUNK {
    char field_0[0xc];
    tagSYM slots[32];
};

struct tagSYMTAB {
    void *field_0;
    SYMKEYCHUNK **keyMap;           // +4
    char field_8[0x38];
    tagBV *frameKeys;               // +0x40
};

struct Tuple {
    void *vtable;                   // 0
    Tuple *next;                    // 4
    unsigned opcode;                // 8
    unsigned char kind;             // 0xc
    unsigned char iflags;           // 0xd
    char field_e[0x12];
    unsigned field_20;
    char field_24[0xc];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *__fastcall FindUseSym(Tuple *, tagSYM *, Tuple **);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
};

// A leaf operand: kind at +0xc, next at +4, the symbol at +0x24.
struct Leaf {
    char field_0[4];
    Leaf *next;                     // +4
    unsigned char kind;             // +0xc
    char field_d[0x17];
    tagSYM *sym;                    // +0x24
};

enum tagMEMPOOL { GdfPool = 9 };

extern __declspec(thread) unsigned char tls_0[0x13000];
#define tls_pasAliasedSyms (*(tagBV **)(tls_0 + 0xec14))
#define tls_symTab        (*(tagSYMTAB **)(tls_0 + 0x11534))

extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

tagBV *__fastcall BvAllocPbv(int);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvFreeNode(tagBV *, tagSBV *);
__declspec(noinline) void __fastcall SbvClrBit(tagBV *, unsigned long);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall GoptCalcLoopLiveOut(tagLOOP *, tagBV *);
tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *);
tagSYM *__fastcall SymKeyToSym(unsigned long);
Tuple *__fastcall GoptFindTreeTop(Tuple *);
unsigned char __fastcall GoptCoveredBySideEffect(Tuple *, Tuple *);

// A fresh kind-9 bit vector.
static __forceinline tagBV *GdfAllocBitVector()
{
    tagBV *bv = BvAllocPbv(GdfPool);
    bv->pool = GdfPool;
    return bv;
}

// SbvNextEx(0, it), inlined: the next key of the vector the iterator is on.
static __forceinline unsigned GdfSbvNextExInl32(tagSBVNEXTPOS *it)
{
    unsigned long i;
    unsigned bits, add, r;
    if (it->remaining == 0) {
        if (!it->node)
            return (unsigned)-1;
        it->node = it->node->next;
        if (!it->node)
            return (unsigned)-1;
        it->remaining = it->node->bits;
    }
    bits = (unsigned)it->remaining;
    if (bits == 0) {
        bits = (unsigned)(it->remaining >> 32);
        add = 32;
    } else {
        add = 0;
    }
    if (!_BitScanForward(&i, bits))
        return (unsigned)-1;
    r = it->node->firstBit + i + add;
    it->remaining &= BIT_clear_masks[r & 63];
    return r;
}

#define GDF_SBV_FOREACH(v, k, it) \
    for ((k) = SbvNextEx((v), &(it)); (k) != (unsigned)-1; (k) = GdfSbvNextExInl32(&(it)))

// The SYM a key names, from the key map.
static __forceinline tagSYM *GdfSymKeyToSymInl(unsigned key)
{
    return &tls_symTab->keyMap[key >> 5]->slots[key & 31];
}

#define LEAF_IS_SYM(l) (((1 << (l)->kind) & 6) != 0)
#define LEAF_SYM(l) ((l)->sym)
#define SYM_BASE_OVL(m, s) ((m)->offset < (s)->size + (s)->offset && (s)->offset < (m)->size + (m)->offset)

// SbvClrBit, inlined.
static __forceinline void SbvClrBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = bv->head;
    unsigned long first = bit & ~63UL;
    for (; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return;
            node->bits &= BIT_clear_masks[bit & 63];
            if (!node->bits)
                SbvFreeNode(bv, node);
            return;
        }
}

// SbvSetBit, inlined down to the node lookup.
static __forceinline void SbvSetBitInl(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// Set every member of s's equivalence class that overlaps s in cand's
// complement: clear it from cand, mark s seen (0x40) and set it in newLive.
static __forceinline void GdfDropCandidatesInl(tagSYM *s, tagBV *cand, tagBV *newLive)
{
    tagSYM *m;
    for (m = s->base; m; m = m->equivNext)
        if (m == s || SYM_BASE_OVL(m, s)) {
            m->gflags &= ~0x20;
            SbvClrBit(cand, m->key);
        }
    s->gflags |= 0x40;
    SbvSetBitInl(newLive, s->key);
}

// @ 0x1009cd10 open 92% regalloc: block order and stack-slot assignment differ; the original pushes edi at entry and keeps b in esi
void __fastcall GdfModifyLoopBottomLiveOut(tagBLOCK *b)
{
    tagBLOCK *hdr = FgFindBackArcDest(b);
    tagLOOP *lp = b->loop;
    tagBV *cand, *loopLive, *newLive = 0;
    tagSBVNEXTPOS it;
    unsigned k;
    tagSYM *s, *m;

    if (!(hdr->loop == lp && lp && lp->tail == b && !(lp->flags & 1)))
        return;
    cand = GdfAllocBitVector();
    SbvCopy(cand, b->liveOut);
    SbvAnd(cand, tls_symTab->frameKeys);
    GDF_SBV_FOREACH(tls_pasAliasedSyms, k, it) {         // aliased syms cannot be proven dead
        s = GdfSymKeyToSymInl(k);
        for (m = s->base; m; m = m->equivNext)
            if (m == s || SYM_BASE_OVL(m, s))
                SbvClrBitInl(cand, m->key);
    }
    loopLive = 0;
    if (cand->head) {
        loopLive = GdfAllocBitVector();
        GoptCalcLoopLiveOut(lp, loopLive);
        GDF_SBV_FOREACH(loopLive, k, it) {               // live out of the loop
            s = GdfSymKeyToSymInl(k);
            for (m = s->base; m; m = m->equivNext)
                if (m == s || SYM_BASE_OVL(m, s))
                    SbvClrBitInl(cand, m->key);
        }
        if (cand->head) {
            tagBLOCK *blk;
            GDF_SBV_FOREACH(cand, k, it)
                SymKeyToSym(k)->gflags |= 0x20;            newLive = GdfAllocBitVector();
            for (blk = hdr; blk != b->next; blk = blk->next) {
                Tuple *t;
                for (t = blk->first->next; t != blk->end; t = t->next) {
                    Leaf *l;
                    if (!(t->iflags & 1))
                        continue;
                    for (l = (Leaf *)t->src; l; l = l->next) {
                        if (!LEAF_IS_SYM(l))
                            continue;
                        s = LEAF_SYM(l);
                        if (!(s->gflags & 0x20)) {
                            if (s->base->ssr && !(s->gflags & 0x40))
                                GdfDropCandidatesInl(s, cand, newLive);
                        } else {
                            Tuple *tree = t;
                            Tuple *d = t->dst;
                            Tuple *use;
                            if (d && LEAF_IS_SYM((Leaf *)d) && ((Leaf *)d)->sym->base &&
                                (use = Tuple::FindUseSym(t, ((Leaf *)d)->sym, &use)) != 0)
                                tree = GoptFindTreeTop(use);
                            if (tree && tree->opcode == 0x510 && Tuple::CmpLeafs(tree->dst, (Tuple *)l) == 0 &&
                                !GoptCoveredBySideEffect(t, (Tuple *)l))
                                continue;
                            GdfDropCandidatesInl(s, cand, newLive);
                        }
                    }
                    for (l = (Leaf *)t->dst; l; l = l->next) {
                        if (!LEAF_IS_SYM(l))
                            continue;
                        s = LEAF_SYM(l);
                        if (!(s->gflags & 0x20)) {
                            if (s->base->ssr && !(s->gflags & 0x40))
                                GdfDropCandidatesInl(s, cand, newLive);
                        } else if (t->opcode != 0x510) {
                            GdfDropCandidatesInl(s, cand, newLive);
                        }
                    }
                }
            }
            GDF_SBV_FOREACH(newLive, k, it)
                GdfSymKeyToSymInl(k)->gflags &= ~0x40;
            GDF_SBV_FOREACH(cand, k, it)
                SymKeyToSym(k)->gflags &= ~0x20;
            if (cand->head) {
                SbvMinus(b->liveOut, cand);
                SbvOr(b->deadOut, cand);
            }
        }
        SbvFree(loopLive);
    }
    SbvFree(cand);
    if (newLive)
        SbvFree(newLive);
}
