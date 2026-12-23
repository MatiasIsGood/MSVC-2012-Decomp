// @ 0x1018f920 open 86% layout: the profile order and cold pieces of this 1498-byte function full of inlined rwlock/btree checks and symbol-equivalence walks differ, and our frame is 0x3c instead of 0x44 with different register homes for cur/inner/l; the /GS cookie is reproduced with `// build: /GS`
// build: /GS
// gz.obj: insert the /RTCu runtime checks into a function: a flag per tracked local,
// cleared at its scope pragma, set before every definition and tested before every use
// that no definition reaches.
#include <intrin.h>
#include <malloc.h>

struct tagSYMBOL;
struct tagBLOCK;
struct tagBV;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_8 = 8 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned field_1c;                              // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; struct tagSYM *sym; };    // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    unsigned char get_kind();
    unsigned long get_opcode();
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *FindDstSym(Tuple *, struct tagSYM *);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    int field_14;                                   // 0x14
    Tuple *def;                                     // 0x18
    int field_1c;                                   // 0x1c
    unsigned key;                                   // 0x20
    unsigned size;                                  // 0x24
    unsigned offset;                                // 0x28
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[4];
    struct tagFLOWGRAPH *graph;                      // 0x08
    char field_c[0x3c];
    int baseLine;                                   // 0x48
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct RTCUNINIT {
    tagSYM *sym;                                    // 0x00
    unsigned idx;                                   // 0x04
    RTCUNINIT *next;                                // 0x08
};

struct TlsBlock {
    char field_0[0xdcb0];
    int lineNumber;                                 // 0xdcb0
    char field_dcb4[8];
    int lineOffset;                                 // 0xdcbc
    char field_dcbe[0xe0b4 - 0xdcbe];
    RTCUNINIT *rtcSymList;                          // 0xe0b4
    unsigned rtcCount;                              // 0xe0b8
    unsigned rtcMaxKey;                             // 0xe0bc
    Tuple **rtcFlags;                               // 0xe0c0
};

extern int tls_index;
extern TupleType g_103e79c4, g_103e79c8;

extern tagBV *FbvCreate(tagMEMPOOL, unsigned long);
extern void FbvSetBit(tagBV *, unsigned long);
extern unsigned char FbvTestBit(tagBV *, unsigned long);
extern void BvFreePbv(tagBV *);
extern char *getmem(unsigned, unsigned);
extern "C" unsigned __cdecl alloca_probe_16(unsigned);
extern tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
extern tagSYM *SSGetBESym(tagSYMBOL *);
extern unsigned char EquivType(const void *, const void *);
extern void __fastcall RtcUninitUse(Tuple *, int, tagSYM *);
extern void __fastcall RtcUninitDef(Tuple *, int, tagSYM *);

static __forceinline int RtcTracked(tagBV *bv, unsigned *idxOf, tagSYM *s, unsigned *out, unsigned maxKey)
{
    unsigned i;
    if (s->key > maxKey)
        return 0;
    i = idxOf[s->key];
    if (i == 0xffffffff || !FbvTestBit(bv, i))
        return 0;
    *out = i;
    return 1;
}

void __fastcall RtcUninitMakeChecks(tagFUNC *f)
{
    int depth = 0;
    TlsBlock *state = (TlsBlock *)*(void **)(__readfsdword(0x2c) + tls_index * 4);
    if (state->rtcCount == 0)
        return;
    tagBV *bv = FbvCreate(MEMPOOL_8, state->rtcCount);
    state->rtcFlags = (Tuple **)getmem(8, state->rtcCount * 4);
    unsigned *idxOf = (unsigned *)_alloca((state->rtcMaxKey + 1) * 4);
    for (unsigned i = 0; i <= state->rtcMaxKey; i++)
        idxOf[i] = 0xffffffff;
    for (RTCUNINIT *n = state->rtcSymList; n; n = n->next) {
        FbvSetBit(bv, n->idx);
        idxOf[n->sym->key] = n->idx;
    }
    for (unsigned i = 0; i < state->rtcCount; i++) {
        tagSYMBOL *s = newname(2, 1, 1, MEMPOOL_0, 4, 0);
        state->rtcFlags[i] = Tuple::MakeUserVar(s);
    }

    Tuple *end = f->graph->last->last;
    Tuple *t = f->graph->first->marker->next;
    while (t != end) {
        Tuple *cur = t;
        t = t->next;
        if (cur->line != 0) {
            state->lineOffset = cur->line;
            state->lineNumber = f->baseLine + cur->line;
        }
        if (cur->kind == 0x16 && cur->opcode == 0x598) {
            for (int *pl = (int *)cur->field_28; pl; pl = (int *)pl[0]) {
                for (tagSYM *s = SSGetBESym((tagSYMBOL *)pl[1]); s; s = s->equivNext) {
                    unsigned k;
                    if (RtcTracked(bv, idxOf, s, &k, state->rtcMaxKey)) {
                        Tuple *icon = Tuple::MakeIntConst(g_103e79c4, 0);
                        Tuple::MakeUnary(0x510, g_103e79c4, state->rtcFlags[k], icon,
                                         Tuple::InsertAfter, cur);
                    }
                }
            }
        } else if (cur->flags & 1) {
            Tuple *inner = cur;
            if (cur->get_kind() == 0x15 && cur->opcode == 0x555)
                inner = (Tuple *)cur->field_3c;
            do {
                if (inner->flags & 1) {
                    Tuple *l;
                    for (l = inner->src; l; l = l->next) {
                        if (l->kind == 2) {
                            tagSYM *s = l->sym;
                            unsigned k;
                            if (s->base != s ||
                                (!EquivType(&l->type, &g_103e79c8) &&
                                 ((l->type.BaseType() != 6 && l->type.BaseType() != 7) ||
                                  (l->type.bits & 0xfff) != 1))) {
                                if (RtcTracked(bv, idxOf, s, &k, state->rtcMaxKey)) {
                                    int found = 0;
                                    int cnt = depth;
                                    Tuple *o;
                                    Tuple *p;
                                    for (o = inner->src; o && o != l; o = o->next)
                                        if (((1 << o->kind) & 6) && o->sym->def)
                                            cnt++;
                                    for (p = cur->prev; p && cnt; p = p->prev) {
                                        Tuple *q;
                                        if (Tuple::FindDstSym(p, s))
                                            found = 1;
                                        if (p->flags & 1) {
                                            for (q = p->src; q; q = q->next)
                                                if (((1 << q->kind) & 6) && q->sym->def)
                                                    cnt++;
                                            for (q = p->dst; q; q = q->next)
                                                if (((1 << q->kind) & 6) && q->sym->def)
                                                    cnt--;
                                        }
                                    }
                                    if (!found)
                                        RtcUninitUse(cur, k, s);
                                }
                            } else if (s->def) {
                                depth--;
                            }
                        } else if (l->kind == 3) {
                            for (tagSYM *e = ((tagSYM *)l->sym)->base; e; e = e->equivNext) {
                                unsigned k;
                                if (e->key > state->rtcMaxKey)
                                    continue;
                                if (RtcTracked(bv, idxOf, e, &k, state->rtcMaxKey)) {
                                    Tuple *icon = Tuple::MakeIntConst(g_103e79c4, 1);
                                    Tuple::MakeUnary(0x510, g_103e79c4, state->rtcFlags[k], icon,
                                                     Tuple::InsertBefore, cur);
                                }
                            }
                        }
                        if (((1 << l->kind) & 6) && l->sym->def)
                            depth--;
                    }
                    for (l = inner->dst; l; l = l->next) {
                        if (((1 << l->kind) & 6) && l->sym->def)
                            depth++;
                        if (l->kind == 2) {
                            tagSYM *s = l->sym;
                            for (tagSYM *e = s->base; e; e = e->equivNext) {
                                unsigned k;
                                if (e->key > state->rtcMaxKey)
                                    continue;
                                if (s != e && (e->size + e->offset <= s->offset ||
                                               s->size + s->offset <= e->offset))
                                    continue;
                                if (RtcTracked(bv, idxOf, e, &k, state->rtcMaxKey))
                                    RtcUninitDef(cur, k, s);
                            }
                        }
                    }
                }
            } while (cur->get_kind() == 0x15 && cur->get_opcode() == 0x555 &&
                     (inner = inner->next) != 0);
        }
    }
    BvFreePbv(bv);
    state->rtcSymList = 0;
    state->rtcCount = 0;
    state->rtcMaxKey = 0;
}
