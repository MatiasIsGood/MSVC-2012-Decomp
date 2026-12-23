// @ 0x10099830 open 85% regalloc: 2012 body differs from the 2005 reconstruction in the PAS/alias walks (pointsAt list at PAS+0x38, SbvTestAndSetBit/SbvGetOrAddNode where 2005 used SbvSetBitInl), the pass-3 kind switch does not become a jump table, profile-driven block order, frame 0x20 vs 0x34
// GdfMarkRegionConstantsLoop (globdf.obj): for one loop, collect the syms and
// PASes the loop may write, then mark the source operands whose value cannot
// change inside it (four passes over the loop body).
#include "tuple.h"

struct tagLOOP;
struct tagBLOCK;
struct tagBV;
struct tagSYM;
struct tagPAS;

struct tagLOOP {
    tagLOOP *next;                 // 0x00
    tagLOOP *child;                // 0x04
    tagLOOP *parent;               // 0x08
    char field_c[8];               // 0x0c
    tagBLOCK *head;                // 0x14
    tagBLOCK *tail;                // 0x18
    char field_1c[0x18];           // 0x1c
    tagBV *regConst;               // 0x34
    char field_38[0x14];           // 0x38
    unsigned flags;                // 0x4c
};

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    void *incoming;                // 0x08
    void *outgoing;                // 0x0c
    char field_10[8];              // 0x10
    unsigned flags;                // 0x18
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};

struct BvNode {
    unsigned base;                 // 0x00
    unsigned lo;                   // 0x04
    unsigned hi;                   // 0x08
    BvNode *next;                  // 0x0c
};
struct tagBV {
    BvNode *nodes;                 // 0x00
    signed char width;             // 0x04
    char pad[3];
};

struct PASNODE {
    PASNODE *next;                 // 0x00
    tagSYM *sym;                   // 0x04
};

struct tagPAS {
    char field_0[0x38];
    PASNODE *pointsAt;             // 0x38
};

struct tagSYM {
    char field_0[8];               // 0x00
    unsigned char kind;            // 0x08
    char field_9[3];               // 0x09
    tagSYM *base;                  // 0x0c
    tagSYM *equivNext;             // 0x10
    int ty;                        // 0x14
    Tuple *def;                    // 0x18
    void *hsh;                     // 0x1c
    unsigned long key;             // 0x20
    int size;                      // 0x24
    int offset;                    // 0x28
    char field_2c[0xc];            // 0x2c
    PASNODE *pasList;              // 0x38
};

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define DD70 (*(tagBV **)(tls_0 + 0xdd70))
#define DD78 (*(tagBV **)(tls_0 + 0xdd78))
#define DD7C (*(tagBV **)(tls_0 + 0xdd7c))

extern unsigned __int64 BIT_masks[];
extern unsigned g_100013b4[];

enum tagMEMPOOL { MEMPOOL_3 = 3 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
BvNode *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
BvNode *__fastcall SbvAlloc(tagBV *);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
tagPAS *__fastcall ItfGetPas(unsigned);
tagSYM *__fastcall SymKeyToSym(unsigned long);

static __forceinline tagBV *SbvCreateInl(int n)
{
    tagBV *v = BvAllocPbv((tagMEMPOOL)n);
    v->width = (signed char)n;
    return v;
}

static __forceinline BvNode *SbvBitNode(tagBV *bv, unsigned long bit)
{
    BvNode *n = SbvGetOrAddNode(bv, bit);
    n->lo |= (unsigned)BIT_masks[bit & 0x3f];
    n->hi |= g_100013b4[bit & 0x3f];
    return n;
}

static __forceinline unsigned char SbvTestBitInl(tagBV *bv, unsigned long bit)
{
    unsigned chunk = (unsigned)bit & 0xffffffc0;
    for (BvNode *n = bv->nodes; n; n = n->next) {
        if (n->base >= chunk)
            return n->base == chunk && (n->lo & (unsigned)BIT_masks[bit & 0x3f]) != 0;
    }
    return 0;
}

static __forceinline int SymBaseOverlap(tagSYM *m, tagSYM *s)
{
    return m->offset < s->size + s->offset && s->offset < m->size + m->offset;
}

static __forceinline void GdfSetOverlapping(tagSYM *s, tagBV *set)
{
    for (tagSYM *m = s->base; m; m = m->equivNext)
        if (m == s || SymBaseOverlap(m, s))
            SbvBitNode(set, m->key);
}

void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *loop)
{
    tagBLOCK *b, *endb;

    for (tagLOOP *c = loop->child; c; c = c->next)
        GdfMarkRegionConstantsLoop(c);
    if (loop->flags & 1) {
        loop->regConst = SbvCreateInl(3);
        return;
    }
    endb = (tagBLOCK *)loop->tail->next;
    // pass 1: the syms and PASes the loop may write
    for (b = loop->head; b != endb; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *l = t->dst; l; l = l->next) {
                if (l->kind <= 2) {
                    if (l->sym->def == 0)
                        GdfSetOverlapping(l->sym, DD78);
                } else {
                    unsigned pas = (unsigned)l->field_24;
                    if (!SbvTestAndSetBit(DD7C, pas)) {
                        tagPAS *p = ItfGetPas(pas);
                        for (PASNODE *nd = p->pointsAt; nd; nd = nd->next) {
                            if (nd->sym->kind == 0xc) {
                                for (PASNODE *q = nd->sym->pasList; q; q = q->next)
                                    GdfSetOverlapping(q->sym, DD78);
                            } else
                                GdfSetOverlapping(nd->sym, DD78);
                        }
                    }
                }
            }
        }
    }
    // pass 2: the constants: user syms minus altered
    loop->regConst = SbvCreateInl(3);
    SbvCopy(DD70, loop->regConst);
    SbvMinus(DD78, loop->regConst);
    // pass 3: mark the constant source operands
    for (b = loop->head; b != endb; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *l = t->src; l; l = l->next) {
                int notconst = 0;
                l->operandFlags &= ~0x20000;
                switch (l->kind) {
                case 1: case 2:
                    if (l->sym->def == 0 && !SbvTestBitInl(DD78, l->sym->key))
                        l->operandFlags |= 0x20000;
                    break;
                case 3: {
                    tagPAS *p = ItfGetPas((unsigned)l->field_24);
                    for (PASNODE *nd = p->pointsAt; nd && !notconst; nd = nd->next) {
                        if (nd->sym->kind == 0xc) {
                            for (PASNODE *q = nd->sym->pasList; q && !notconst; q = q->next)
                                for (tagSYM *m = q->sym->base; m; m = m->equivNext)
                                    if (SbvTestBitInl(DD78, m->key)) { notconst = 1; break; }
                        } else {
                            for (tagSYM *m = nd->sym->base; m; m = m->equivNext)
                                if (SbvTestBitInl(DD78, m->key)) { notconst = 1; break; }
                        }
                    }
                    if (notconst)
                        break;
                }
                // fall through: an address expression
                case 4:
                    if (l->opcode == 0x4fe) {
                        Tuple *base = l->src;
                        if (!base || base->kind != 1 || base->sym->def == 0) {
                            if (!SbvTestBitInl(DD78, base->sym->key))
                                l->operandFlags |= 0x20000;
                        }
                    } else
                        l->operandFlags |= 0x20000;
                    break;
                case 5: case 6: case 7: case 8: case 9:
                    l->operandFlags |= 0x20000;
                    break;
                }
            }
        }
    }
    // pass 4: extend the mark to single-def temps computed only from constants
    for (b = loop->head; b != endb; b = b->next) {
        if (b->flags & 1)
            continue;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            Tuple *d;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            d = t->dst;
            if (d && ((1 << d->kind) & 6) && d->sym->def && !(d->operandFlags & 0x20000)) {
                Tuple *l;
                for (l = t->src; l; l = l->next)
                    if (!(l->operandFlags & 0x20000))
                        break;
                if (l == 0) {
                    Tuple *use;
                    d->operandFlags |= 0x20000;
                    Tuple::FindUse(t, &use);
                    use->operandFlags |= 0x20000;
                }
            }
        }
        b->flags |= 1;
    }
}
