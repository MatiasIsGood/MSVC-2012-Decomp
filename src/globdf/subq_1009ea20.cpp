// globdf.obj: remove assignments whose destination is dead over [first, last].
// Ported from the 2005 compiler's globdf.c (globdf.obj), with the helpers the
// 2012 build inlined written out as statics.
#include "tuple.h"

struct tagSYM;
struct tagBV;
struct tagBLOCK;
struct tagLOOP;

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // equivalence class
    tagSYM *equivNext;
    void *def;
    char field_18[0x10];
    int size, offset;
    unsigned key;
    tagSYM *indirNext;              // +0x2c
    char field_30[8];
    unsigned char live;             // +0x38
    unsigned char dead;             // +0x39
    unsigned short gflags;          // +0x3a
};

struct BvNode {
    unsigned base;                  // +0
    unsigned lo;                    // +4
    unsigned hi;                    // +8
    BvNode *next;                   // +0xc
};
struct tagBV {
    BvNode *nodes;                  // +0
    signed char width;              // +4
};

struct GdfEdge {
    GdfEdge *next_succ;
    tagBLOCK *dst;
};

struct tagLOOP {
    tagBLOCK *head;
    tagBLOCK *pad;
};

struct tagBLOCK {
    tagBLOCK *next;                 // +0
    tagBLOCK *prev;                 // +4
    char pad_8[0x14];
    Tuple *first;                   // +0x1c
    Tuple *end;                     // +0x20
    char pad_24[8];
    GdfEdge *succs;                 // +0x2c
    tagBV *liveOut;                 // +0x30
    tagBV *deadOut;                 // +0x34
    tagBV *liveIn;                  // +0x38
    tagBV *deadIn;                  // +0x3c
    int number;
    int flags;
    tagLOOP *loop;
    tagBV *liveGen, *liveKill, *deadGen, *deadKill;
};

struct GdfThread {
    char field_0[0xdd44];
    tagBV *modifiableGlobalsAndStatics;  // +0xdd44
    char field_dd48[4];
    tagBV *modifiable2;                 // +0xdd4c
    char field_dd50[4];
    tagBV *set_dd54;                    // +0xdd54
    tagBV *set_dd58;                    // +0xdd58
    tagBV *set_dd5c;                    // +0xdd5c
    tagBV *set_dd60;                    // +0xdd60
    tagBV *availGen;                    // +0xdd64
    tagBV *availKill;                   // +0xdd68
    tagBV *availAltered;                // +0xdd6c
    char field_dd70[4];
    tagBV *userNonEquivBaseSyms;        // +0xdd74
    char field_dd78[8];
    tagSYM *deadIndirList;              // +0xdd80
    char field_dd84;
    unsigned char inSdsuForm;           // +0xdd85
};
extern __declspec(thread) GdfThread tls_8;

extern int GoptInSdsuForm;
extern int GoptDeletedLoopLiveInVariable;
extern int GoptIgnoreIncrements;
extern int Wvm_flag;
extern int GoptEquivMemberLive;
extern tagBV *GdfLiveGen, *GdfLiveKill, *GdfDeadGen, *GdfDeadKill;

void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
tagBV *__fastcall BvAllocPbv(int);
void __fastcall GdfUpdateDeadKillForAliasedSyms();
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms();
tagBLOCK *__fastcall GdfFindStartOfLoop(tagBLOCK *);
void __fastcall GdfCalcLiveDead(tagBLOCK *, tagBLOCK *);
void __fastcall GdfInstrLiveDead(Tuple **, int, Tuple *, tagBV *, tagBV *, Tuple **);
void __fastcall GdfModifyLoopBottomLiveOut(tagBLOCK *);
void __fastcall GdfTermGenKillForAvail();
void __fastcall GdfGenAliases(unsigned);
unsigned char __fastcall GdfIsSymLive(tagSYM *, tagBV *);
unsigned char __fastcall GdfIsSymDead(tagSYM *, tagBV *);
void __fastcall GdfUpdateDeadIndirList(tagSYM *, unsigned);
void __fastcall GdfUpdateGenKillForAvail(Tuple *);
void __fastcall GdfZeroGenKillForAvail();
void __fastcall GdfKillExpr(tagSYM *, tagSYM *);

static __forceinline int isSymKind(unsigned char kind)
{
    return kind == 1 || kind == 2;   // TK_REG, TK_SYM
}

// A definition of s: it kills every class member that lies inside s's bytes.
static __forceinline void GdfKillSym(tagSYM *s)
{
    tagSYM *base = s->base, *m;
    if (base && (base->gflags & 0x400))
        return;
    for (m = base; m; m = m->equivNext) {
        if (s->offset <= m->offset && s->size + s->offset >= m->size + m->offset) {
            SbvSetBit(GdfLiveKill, m->key);
            SbvClrBit(GdfLiveGen, m->key);
            SbvSetBit(GdfDeadGen, m->key);
            SbvClrBit(GdfDeadKill, m->key);
        }
    }
}

// A use of s: it is live above here and no longer killed.
static __forceinline void GdfGenSym(tagSYM *s)
{
    tagSYM *base = s->base, *m;
    if (base && (base->gflags & 0x400))
        return;
    SbvSetBit(GdfLiveGen, s->key);
    SbvClrBit(GdfLiveKill, s->key);
    for (m = s->base; m; m = m->equivNext) {
        if (m == s || (m->offset <= s->offset && m->size + m->offset >= s->size + s->offset)) {
            SbvClrBit(GdfDeadGen, m->key);
            SbvSetBit(GdfDeadKill, m->key);
        }
    }
}

// One instruction seen backwards: destinations kill, sources gen.
static void GdfUpdateGenKillForLiveDead(Tuple *t, tagBLOCK *b)
{
    Tuple *l;
    unsigned char mark = (unsigned char)(t->operandFlags >> 8);   // byte at +0x1d

    (void)b;
    if ((GoptIgnoreIncrements && mark == 4) || mark == 2 || mark == 1 || (mark == 0x12))
        return;
    for (l = t->dst; l; l = l->next) {
        if (isSymKind(l->kind) && !l->sym->def)
            GdfKillSym(l->sym);
    }
    for (l = t->src; l; l = l->next) {
        switch (l->kind) {
        case 1:
        case 2:
            if (!l->sym->def)
                GdfGenSym(l->sym);
            break;
        case 0x0b:
            GdfGenAliases(l->field_24);
            break;
        case 0x0c:
            GdfGenAliases((unsigned)l->indirectSym);
            break;
        default:
            break;
        }
    }
}

// Per block of a loop bottom: rebuild the four gen/kill sets.
static __declspec(noinline) void GdfCalcGenKillForLiveDead(tagBLOCK *b)
{
    Tuple *t;

    GdfLiveGen = b->liveGen;
    GdfLiveKill = b->liveKill;
    GdfDeadGen = b->deadGen;
    GdfDeadKill = b->deadKill;
    SbvFreeList(GdfLiveGen);
    SbvFreeList(GdfLiveKill);
    SbvFreeList(GdfDeadGen);
    SbvFreeList(GdfDeadKill);
    SbvFreeList(b->liveIn);
    SbvFreeList(b->liveOut);
    SbvFreeList(b->deadIn);
    SbvFreeList(b->deadOut);
    if (!b->next)
        SbvCopy(b->liveOut, tls_8.modifiableGlobalsAndStatics);
    for (t = b->end->prev; t != b->first; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            GdfUpdateGenKillForLiveDead(t, b);
    SbvAnd(tls_8.userNonEquivBaseSyms, GdfDeadGen);
}

// @ 0x1009ea20 open 11%
void __fastcall GdfRemoveDeadStores(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *b, *stop = first->prev;
    Tuple *t, *next, *l;
    GdfEdge *e;

    if (!last->next)
        SbvCopy(last->liveOut, tls_8.modifiableGlobalsAndStatics);
    for (b = last; b != stop; b = b->prev) {
        for (t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (t->opcode == 0x553 && t->intrinNum == 0xde) {
                Tuple *use = Tuple::FindUse(t, 0);
                if (use->opcode == 0x510) {
                    Tuple *d = use->dst;
                    if (isSymKind(d->kind)) {
                        tagSYM *ds = d->sym, *ssr = (tagSYM *)ds->base;
                        if (ssr && ssr->gflags == 0x4000)
                            ds->live |= 0x40;
                    }
                }
            }
            for (l = t->src; l; l = l->next) {
                if (isSymKind(l->kind)) {
                    tagSYM *s = l->sym;
                    s->gflags &= 0xff9f;
                    s->live = 0;
                    s->dead = 0;
                    l->operandFlags &= ~0x4000;
                } else if (l->kind == 0x0c && l->indirectSym) {
                    l->indirectSym->live = 0;
                    l->indirectSym->dead = 0;
                }
            }
            for (l = t->dst; l; l = l->next) {
                if (isSymKind(l->kind)) {
                    tagSYM *s = l->sym;
                    s->gflags &= 0xff9f;
                    s->live = 0;
                    s->dead = 0;
                    l->operandFlags &= ~0x4000;
                } else if (l->kind == 0x0c && l->indirectSym) {
                    l->indirectSym->live = 0;
                    l->indirectSym->dead = 0;
                }
            }
        }
    }
    GdfUpdateDeadKillForAliasedSyms();
    tls_8.availGen = BvAllocPbv(9);
    tls_8.availGen->width = 9;
    tls_8.availKill = BvAllocPbv(9);
    tls_8.availKill->width = 9;
    tls_8.availAltered = BvAllocPbv(9);
    tls_8.availAltered->width = 9;
    tls_8.userNonEquivBaseSyms = GdfCalcUserNonEquivBaseSyms();
    for (b = last; b != stop; b = b->prev) {
        tagBV *live = b->liveIn, *dead = b->deadIn;
        int loopBottom = 0;
        tagBLOCK *p;

        for (e = b->succs; e; e = e->next_succ) {
            if (b->number >= e->dst->number) {
                tagBLOCK *start = GdfFindStartOfLoop(b);
                tagLOOP *lp = start->loop;
                if (lp && lp->head == start && lp->pad)
                    start = lp->pad;
                for (p = b; p != start->prev; p = p->prev)
                    GdfCalcGenKillForLiveDead(p);
                GdfCalcLiveDead(start, b);
                loopBottom = 1;
                break;
            }
        }
        if (b->succs && !(b->flags & 0x40)) {   // GNF_SHARE_OUT
            e = b->succs;
            SbvFreeList(b->liveOut);
            SbvCopy(e->dst->liveIn, b->liveOut);
            SbvFreeList(b->deadOut);
            SbvCopy(e->dst->deadIn, b->deadOut);
            for (e = e->next_succ; e; e = e->next_succ) {
                SbvOr(e->dst->liveIn, b->liveOut);
                SbvAnd(e->dst->deadIn, b->deadOut);
            }
            if (loopBottom && GoptInSdsuForm)
                GdfModifyLoopBottomLiveOut(b);
        }
        if (GoptDeletedLoopLiveInVariable || !b->loop || !b->loop->pad)
            tls_8.deadIndirList = 0;
        else
            tls_8.deadIndirList = (tagSYM *)b->loop->pad;
        live = b->liveIn;
        dead = b->deadIn;
        SbvCopy(b->liveOut, live);
        SbvCopy(b->deadOut, dead);
        while (tls_8.deadIndirList) {
            tls_8.deadIndirList->dead = 0;
            tls_8.deadIndirList = tls_8.deadIndirList->indirNext;
        }
        for (t = b->end->prev; t != b->first; t = next) {
            next = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            GdfInstrLiveDead(&next, 0, t, live, dead, &next);
        }
        SbvAnd(tls_8.userNonEquivBaseSyms, dead);
    }
    SbvFree(tls_8.userNonEquivBaseSyms);
    GdfTermGenKillForAvail();
}
