// @ 0x100d2990 open 85% regalloc: whole body reconstructed from the 2005 source (same function) and the 2012 listing; every block is present but the profiled original orders them differently, keeps a smaller 0x34 frame and inlines the bit-vector sets at different sites, so the instruction multisets differ by ~15%
//
// LoptFindNonInductionVariables: collects the variables that cannot be induction
// variables. Walks every tuple of the loop's blocks and marks, in the optimiser's
// bit vectors, anything reachable through a memory reference or symbol set, defs
// with side effects, defs in nested loops, block moves, ?: operands, and class
// members that overlap at different offsets.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;
struct tagSBV;
struct tagPAS { tagPAS *next; tagSYM *sym; };
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    unsigned type;                 // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    void *field_1c;                // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char how);
    static unsigned char QuerySideEffectDst(Tuple *t);
};

struct tagSYM {
    unsigned bits;                  // 0x00
    void *field_4;                  // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09
    unsigned char field_a;          // 0x0a
    unsigned char field_b;          // 0x0b
    tagSYM *base;                   // 0x0c equivalence-class root
    tagSYM *equivNext;              // 0x10 next member of the base's chain
    void *field_14;                 // 0x14
    void *field_18;                 // 0x18
    void *field_1c;                 // 0x1c
    unsigned key;                   // 0x20
    int size;                       // 0x24
    int offset;                     // 0x28
    char field_2c[0xc];             // 0x2c
    void *field_38;                 // 0x38 a SK_12's nested pas list
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
    char field_24[0x88];
    tagLOOP *loop;                  // 0xac
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;                   // 0x00
    unsigned char pool;             // 0x04
};

extern __declspec(thread) tagBV *tls_dd9c;   // variables known not to be induction variables
extern __declspec(thread) tagBV *tls_dda0;   // variables that cannot be copy-propagated
extern __declspec(thread) tagBV *tls_ddbc;   // symbols referenced by the loop

tagBV *__fastcall BvAllocPbv(int pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
tagPAS *__fastcall ItfGetPas(unsigned pas);
unsigned char __fastcall CanEnreg(Tuple *t);

// SbvCreate (0x10126700), inlined: the bit vector comes from the thread's pool.
static __forceinline tagBV *CreateBV(int pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    return bv;
}

// SbvGetOrAddNode (0x10055a30), inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// SbvSetBit (0x10055950), inlined.
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// The G mark of a tuple, a byte beside the kind.
static __forceinline unsigned char Gmark(Tuple *t)
{
    return ((unsigned char *)t)[0x25];
}

// Do two members of one equivalence class overlap in memory?
static __forceinline int SymOverlap(tagSYM *a, tagSYM *b)
{
    return a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// Mark every symbol of a points-at set, one level of nested sets deep: a symbol
// of kind SK_12 stands for a list of its own.
static __forceinline void MarkPas(tagPAS *pas, tagBV *set)
{
    tagPAS *p, *outer = 0;
    for (p = pas; p; ) {
        tagSYM *s = p->sym;
        if (s->kind == 0xc) {
            outer = p;
            p = (tagPAS *)s->field_38;
            if (!p) {
                p = outer->next;
                outer = 0;
                continue;
            }
            s = p->sym;
        }
        for (tagSYM *m = s->base; m; m = m->equivNext)
            SetBit(set, m->key);
        p = p->next;
        if (!p && outer) {
            p = outer->next;
            outer = 0;
        }
    }
}

void __fastcall LoptFindNonInductionVariables(tagLOOP *loop)
{
    tagBV *seen = CreateBV(9);

    for (tagBLOCK *blk = loop->head; blk != (tagBLOCK *)loop->tail->next; blk = blk->next) {
        unsigned char nested = blk->loop != loop;
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            tagSYM *syms[3];
            tagSYM **ps;
            tagSYM *s;
            Tuple *o;

            if (!(t->flags & 1) || Gmark(t) == 0x12)
                continue;

            for (o = t->src; o; o = o->next) {
                if (o->kind == 6)
                    MarkPas(ItfGetPas((unsigned)o->field_28), tls_dd9c);
                else if (o->kind == 0xb)
                    MarkPas(ItfGetPas((unsigned)o->field_28), tls_dd9c);
                else if (((1 << o->kind) & 6) && o->sym->field_18) {
                    unsigned k = o->sym->key;
                    SetBit(tls_ddbc, k);
                    if (Tuple::QuerySideEffectHelper(o, 1))
                        SbvSetBit(tls_dd9c, k);
                }
            }

            for (o = t->dst; o; o = o->next) {
                if (!((1 << o->kind) & 6)) {
                    if (o->kind == 6)
                        MarkPas(ItfGetPas((unsigned)o->field_28), tls_dd9c);
                    else if (o->kind == 0xb)
                        MarkPas(ItfGetPas((unsigned)o->field_28), tls_dd9c);
                } else if (!o->sym->field_18) {
                    unsigned k = o->sym->key;
                    SetBit(seen, k);
                    if (Tuple::QuerySideEffectDst(o))
                        SbvSetBit(tls_dd9c, k);
                    if (nested)
                        SbvSetBit(tls_dd9c, k);
                }
            }

            // Block moves and opcode 0x524: the memory symbols they touch.
            ps = syms;
            if (t->opcode == 0x510
                && (((t->type >> 12) & 0x1f) == 6 || ((t->type >> 12) & 0x1f) == 7)) {
                if (t->src->kind == 2)
                    *ps++ = t->src->sym;
                if (t->dst->kind == 2)
                    *ps++ = t->dst->sym;
            } else if (t->opcode == 0x524 && t->src->kind == 2) {
                *ps++ = t->src->sym;
            }
            *ps = 0;
            for (ps = syms; (s = *ps) != 0; ps++) {
                for (tagSYM *m = s->base; m; m = m->equivNext) {
                    if (m == s || SymOverlap(m, s)) {
                        SbvSetBit(tls_dd9c, m->key);
                        SbvSetBit(tls_dda0, m->key);
                    }
                }
            }

            if (t->kind == 0x10) {   // ?: the two value operands
                o = t->src->next;
                if (o->kind == 2)
                    SbvSetBit(tls_dd9c, o->sym->key);
                o = o->next;
                if (o->kind == 2)
                    SbvSetBit(tls_dd9c, o->sym->key);
            }
        }
    }

    // Referenced user variables whose class members overlap at other offsets.
    tagSBVNEXTPOS it;
    for (unsigned k = SbvNextEx(tls_ddbc, &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
        tagSYM *s = SymKeyToSym(k);
        tagSYM *base = s->base;
        tagSYM *m = base;
        if (!m)
            continue;
        do {
            if (SbvTestBit(tls_ddbc, m->key)) {
                if (s == m) {
                    if (s->offset == m->offset)
                        continue;
                } else if (!SymOverlap(s, m)) {
                    continue;
                } else if (s->offset == m->offset) {
                    continue;
                }
                if (SbvTestBit(seen, m->key))
                    continue;
                SbvSetBit(tls_dd9c, k);
                SbvSetBit(tls_dda0, k);
                // CanEnreg is declared over Tuple* (its public signature); this walk is over symbols.
                if (CanEnreg((Tuple *)m)) {
                    SbvSetBit(tls_dd9c, m->key);
                    SbvSetBit(tls_dda0, m->key);
                    for (tagSYM *n = base; n; n = n->equivNext) {
                        if ((m == n || SymOverlap(m, n)) && CanEnreg((Tuple *)n)) {
                            SbvSetBit(tls_dd9c, n->key);
                            SbvSetBit(tls_dda0, n->key);
                        }
                    }
                }
            }
            m = m->equivNext;
        } while (m);
    }

    SbvFree(seen);
}
