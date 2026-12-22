// build: ltcg
// Subsumption and recalculation in the old register allocator.
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(liveIn)

struct tagFUNC;
struct tagBLOCK;
struct tagDEFLIST;
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { Permanent = 0, Scratch = 9 };
class Tuple;

// The original color_main subset stops before the pseudo's saved use.
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *root, *nextEquiv, *phys;
    Tuple *def;
    char pad_1c[4];
    unsigned long bit;
    int size;
    char pad_28[4];
    tagBLOCK *first, *last;
    char pad_34[0xc];
    Tuple *recalc;
    char pad_44[0x18];
    Tuple *useInstr, *use;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char pad_e[2];
    unsigned type;
    char pad_14[4];
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned char splitFlags; };
    union { tagSYM *reg; tagBV *split; };
    char pad_2c[4];
    Tuple *src, *dst;
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
};
struct tagDEFLIST {
    tagDEFLIST *next;
    Tuple *tuple;
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    tagARC *pred;
    char pad_c[0xc];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x1c];
    tagBV *physIn, *physOut, *liveIn, *liveOut;
};

int ItfPartialInterf(Tuple *, Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern const unsigned short g_1001b2f0[];

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
tagBV *SbvCreateFrom(tagBV *);
void SbvMinus(tagBV *, tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
Tuple *RegFindInSrcList(tagSYM *, Tuple *);
Tuple *RegFindInDstList(tagSYM *, Tuple *);
tagDEFLIST *ColGetNewDefList();
void ColFreeDefLists(tagDEFLIST *);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
tagBLOCK *ColGetInstrBlock(Tuple *);

enum { LastUse = 0x4000, Changed = 0x40000 };

// The complete SubsumeGlobregs implementation is in subsumeglobregs_101bc2a0.cpp.
// As there, the link sees that Remove ignores its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

static __forceinline Tuple *FindReachingDefinition(Tuple *start, tagSYM *pseudo, Tuple *other, int backward)
{
    Tuple *match = 0;
    for (Tuple *t = start->prev; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (match = t->dst; match; match = match->next) {
            if (match->kind == 1 && match->reg == pseudo)
                break;
            if (ItfPartialInterf(match, other))
                return 0;
        }
        if (match)
            break;
        if (backward) {
            for (match = t->src; match; match = match->next)
                if (ItfPartialInterf(match, other))
                    return 0;
        }
    }
    return match;
}

// The earlier use can lose its last-use bit when the two registers become one.
static __forceinline void TransferLastUse(tagDEFLIST *def, Tuple *t, Tuple *src, tagSYM *reg)
{
    src->operandFlags &= ~LastUse;
    for (Tuple *q = t->prev; q != def->tuple; q = q->prev) {
        if (!(q->flags & 1))
            continue;
        Tuple *last = 0;
        for (Tuple *s = q->src; s; s = s->next)
            if (s->kind == 1 && s->reg == reg)
                last = s;
        if (!last)
            continue;
        if (last->operandFlags & LastUse) {
            for (tagDEFLIST *p = def->next; p; p = p->next) {
                if (p->tuple == q && ((1u << (q->dst->kind & 31)) & 6) && q->dst->sym->def) {
                    if (!(q->dst->reg->use->operandFlags & LastUse))
                        p->tuple = 0;
                    break;
                }
            }
            last->operandFlags &= ~LastUse;
            src->operandFlags |= LastUse;
        }
        break;
    }
}

// @ 0x101bc640 open 92% regalloc: the definition list moves to ecx instead of edi and the frame is 24 bytes instead of 28
void __fastcall SubsumePseudos(tagFUNC *, tagDEFLIST *deflist)
{
    for (tagDEFLIST *def = deflist; def; def = def->next) {
        Tuple *t = def->tuple;
        if (!t)
            continue;
        Tuple *dst = t->dst;
        Tuple *src = t->src;
        Tuple *other;
        int backward;
        tagSYM *pseudo;
        tagSYM *sym;
        if (dst->reg->kind == 3) {
            pseudo = dst->reg;
            other = src;
            sym = other->sym;
            backward = 0;
        } else if (src->reg->kind == 3) {
            pseudo = src->reg;
            other = dst;
            sym = other->sym;
            backward = 1;
        } else {
            def->tuple = 0;
            continue;
        }
        tagSYM *reg = other->reg;
        Tuple *use = !backward ? Tuple::FindUseSym(t, dst->sym, 0) : t;
        if (use->opcode == 0x51b || use->opcode == 0x158)
            continue;
        if (!FindReachingDefinition(use, pseudo, other, backward))
            continue;
        if (t->opcode == 0x159 || t->opcode == 0x154 || t->opcode == 0x151 ||
            t->opcode == 0x33e || t->opcode == 0x342 || t->opcode == 0x33c) {
            int width = (unsigned short)other->type & 0xfff;
            if (pseudo->size > width || pseudo->root->size > width)
                continue;
        }
        if (!pseudo->root->nextEquiv)
            pseudo->def = 0;
        else
            SymSetSyDef(pseudo, 0);
        pseudo->useInstr = 0;
        pseudo->use = 0;

        // Only a forward last use ends the walk normally. The allocator
        // asserts on a destination that still names the old pseudo.
        int replaced = 0;
        Tuple *finalUse;
        do {
            do {
                if (!backward)
                    t = t->next;
                else
                    t = t->prev;
            } while (!(t->flags & 1));
            Tuple *s;
            for (s = t->src; s; s = s->next) {
                if (s->kind != 1 || s->reg != pseudo)
                    continue;
                s->operandFlags &= ~15u;
                s->reg = reg;
                if (!replaced && !backward) {
                    s->sym = sym;
                    replaced = 1;
                } else {
                    s->sym = pseudo;
                }
                if (!backward && (s->operandFlags & LastUse))
                    break;
                s->operandFlags |= LastUse;
            }
            finalUse = s;
            if (!finalUse) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (d->kind == 1 && d->reg == pseudo) {
                        d->operandFlags &= ~15u;
                        assert(g_1001b2f0, 585);
                    }
                }
            }
        } while (!finalUse);
        if (!(other->operandFlags & LastUse))
            TransferLastUse(def, t, finalUse, reg);

        Tuple *last = 0;
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->kind == 1 && s->reg == reg) {
                if (last && (last->operandFlags & LastUse)) {
                    last->operandFlags &= ~LastUse;
                    s->operandFlags |= LastUse;
                }
                last = s;
            }
        }
        Tuple::Remove(def->tuple, 0);
    }
}

enum {
    AtEntry = 0x100000, AtExit = 0x200000,
    Appears = 0x400000, HasSplit = 0x800000
};

static __forceinline void RecalcBlockFlags(tagSYM *sym)
{
    tagBLOCK *b = sym->first;
    if (b != sym->last) {
        for (;; b = b->next) {
            b->flags &= ~(AtEntry | Appears | HasSplit);
            for (Tuple *t = b->first; t != b->last; t = t->next) {
                if (!(t->flags & 1)) {
                    if (t->kind == 0x1b && SbvTestBit(t->split, sym->bit)) {
                        b->flags &= ~Appears;
                        b->flags |= HasSplit;
                    }
                } else {
                    unsigned seen = b->flags & Appears;
                    if ((!seen && RegFindInDstList(sym, t)) || (!seen && RegFindInSrcList(sym, t)))
                        b->flags |= Appears;
                }
            }
            if (b->flags & Appears)
                b->flags |= AtExit;
            else
                b->flags &= ~AtExit;
            if (b == sym->last)
                break;
        }

        // Forward availability requires every incoming arc to carry it.
        int changed;
        do {
            changed = 0;
            for (b = sym->first->next; ; b = b->next) {
                if (!(b->flags & AtEntry)) {
                    tagARC *pred;
                    for (pred = b->pred; pred; pred = pred->nextPred)
                        if (!(pred->from->flags & AtExit))
                            break;
                    if (!pred) {
                        b->flags |= AtEntry;
                        if (!(b->flags & HasSplit)) {
                            b->flags |= AtExit;
                            changed = 1;
                        }
                    }
                }
                if (b == sym->last)
                    break;
            }
        } while (changed);
    } else {
        b->flags &= ~AtEntry;
    }
}

static __forceinline void AbandonRecalc(tagBV *inputs, tagDEFLIST *places)
{
    if (inputs)
        SbvFree(inputs);
    if (places)
        ColFreeDefLists(places);
}

// @ 0x101bc990 open 98% frame: the compiler eliminates the saved appearance mask and uses 40 bytes instead of 48
void __fastcall TryToRecalc(tagSYM *sym)
{
    Tuple *def = sym->recalc;
    tagBV *inputs = 0;
    Tuple *memory = 0;
    int count = 0;
    for (Tuple *s = def->src; s; s = s->next) {
        if (Read_kind(s) == 1) {
            if (s->sym->kind != 0xd) {
                if (!inputs) {
                    inputs = BvAllocPbv(Scratch);
                    inputs->pool = Scratch;
                }
                SbvSetBit(inputs, s->reg->bit);
                if (!s->reg->phys)
                    ++count;
            }
        } else if (Read_kind(s) == 2 || Read_kind(s) == 6) {
            memory = s;
        }
    }
    if (count > 1) {
        SbvFree(inputs);
        return;
    }

    RecalcBlockFlags(sym);
    tagBLOCK *extend = 0;
    tagDEFLIST *places = 0;
    tagBLOCK *b;
    for (b = sym->first; ; b = b->next) {
        unsigned available = b->flags & AtEntry;
        int live = SbvTestBit(Read_liveIn(b), sym->bit);
        for (Tuple *t = b->first; t != b->last; t = t->next) {
            if (!(t->flags & 1)) {
                if (Read_kind(t) == 0x1b && SbvTestBit(t->split, sym->bit))
                    available = 0;
                continue;
            }
            if (RegFindInDstList(sym, t)) {
                available = live = 1;
                continue;
            }
            if (!available) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if (Read_kind(s) != 1 || s->reg != sym)
                        continue;
                    if (inputs && SbvTestBit(Read_liveIn(b), sym->bit)) {
                        tagBV *missing = SbvCreateFrom(inputs);
                        SbvMinus(missing, Read_liveIn(b));
                        if (missing->head) {
                            // A single input can reach the first instruction from the only predecessor.
                            if (extend || t != b->first->next || b->pred->nextPred ||
                                !SbvAnyCommon(b->pred->from->liveOut, inputs) || SbvCount(inputs) != 1 ||
                                !t->dst || t->dst->kind != 1 || t->dst->reg->kind != 2 ||
                                !SbvTestBit(inputs, t->dst->reg->bit)) {
                                SbvFree(missing);
                                AbandonRecalc(inputs, places);
                                return;
                            }
                            extend = b;
                        }
                        SbvFree(missing);
                    }
                    tagDEFLIST *site = ColGetNewDefList();
                    site->next = places;
                    site->tuple = t;
                    places = site;
                    if (!(s->operandFlags & LastUse))
                        available = 1;
                    else
                        live = 0;
                }
            }
            if (!live)
                continue;
            if (inputs) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (Read_kind(d) == 1 && d->reg->kind == 2 && SbvTestBit(inputs, d->reg->bit)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
            if (memory) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (ItfPartialInterf(d, memory)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (Read_kind(s) == 1 && s->reg == sym && (s->operandFlags & LastUse))
                    available = live = 0;
            }
        }
        if (b == sym->last)
            break;
    }

    if (!places) {
        if (inputs)
            SbvFree(inputs);
        return;
    }
    if (inputs) {
        for (tagDEFLIST *p = places; p; p = p->next) {
            for (Tuple *t = p->tuple->prev; ; t = t->prev) {
                if (Read_kind(t) == 0x19)
                    break;
                if (!(t->flags & 1))
                    continue;
                for (Tuple *s = t->src; s; s = s->next) {
                    if (Read_kind(s) == 1 && s->reg->kind == 2 && (s->operandFlags & LastUse) &&
                        SbvTestBit(inputs, s->reg->bit)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
        }
        SbvFree(inputs);
    }

    // Only after all interference checks pass can the definition be copied.
    for (tagDEFLIST *p = places; p; p = p->next) {
        Tuple *copy = Tuple::Copy(def, Permanent);
        copy->splitFlags = 0;
        copy->line = p->tuple->line;
        for (Tuple *s = copy->src; s; s = s->next)
            if (Read_kind(s) == 1 && s->sym->kind == 0xd)
                s = GrgChangeRegToImmed(copy, s, s->sym);
        Tuple::InsertBefore(p->tuple, copy);
        ColGetInstrBlock(p->tuple)->flags |= Changed;
    }
    ColFreeDefLists(places);
    sym->flags |= 0x10;
    if (extend) {
        Tuple *s = def->src;
        while (s && !(Read_kind(s) == 1 && s->reg->kind == 2 && s->sym->kind != 0xd))
            s = s->next;
        tagSYM *reg = s->reg;
        SbvSetBit(Read_liveIn(extend), reg->bit);
        if (reg->phys)
            SbvSetBit(extend->physIn, reg->phys->bit);
        for (s = extend->first->next->src; s; s = s->next) {
            if (Read_kind(s) == 1 && s->reg == reg) {
                s->operandFlags |= LastUse;
                break;
            }
        }
    }
}
