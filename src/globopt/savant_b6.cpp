// Batch 6: rehashing the destination of an expression, and the availability calculation of the
// global data flow (globopt.obj, globdf.obj).
#include "tuple.h"

struct tagSYM;
struct tagBV;

// The operand list of an expression: a chain of tuples.
struct SymDefList {
    char pad_0[0xc];
    Tuple *first;                                   // +0xc
};

// A node of a symbol's kill list.
struct SymKillNode {
    SymKillNode *next;                              // +0
    char pad_4[4];
    tagSYM *sym;                                    // +8
};

// One 64-bit chunk of a sparse bit vector.
struct BvNode {
    unsigned base;                                  // +0
    unsigned mask_4;                                // +4
    unsigned mask_8;                                // +8
    BvNode *next;                                   // +0xc
};

struct BvList {
    BvNode *head;                                   // +0
};

// A node of the symbol chain that hangs off tagSYM::field_c.
struct SymChain {
    char pad_0[0x10];
    SymChain *next;                                 // +0x10
    char pad_14[0x10];
    int field_24;                                   // +0x24
    int field_28;                                   // +0x28
};

// What these functions read of a symbol. Offsets are the ones the disassembly uses.
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;                          // +8: kind
    char pad_9[1];
    unsigned char field_a;                          // +0xa: flags
    char pad_b[1];
    void *field_c;                                  // +0xc: the symbol's info
    char pad_10[8];
    void *field_18;                                 // +0x18
    SymDefList *field_1c;                           // +0x1c: the operands of the expression
    unsigned field_20;                              // +0x20: a type-like key
    int field_24;                                   // +0x24
    int field_28;                                   // +0x28
    int field_2c;                                   // +0x2c
    char pad_30[0xa];                               // +0x30..0x39
    unsigned short field_3a;                        // +0x3a: flags
    SymKillNode *field_3c;                          // +0x3c
    char pad_40[8];
    BvList *field_48;                               // +0x48
    char pad_4c[4];
    unsigned field_50;                              // +0x50
};

// A set of memory locations is a tree: each node holds a list of leaves, and a leaf
// tagged 0xc holds the list of child nodes.
struct tagPAS;
struct PasLeaf {
    char pad_0[8];
    int field_8;                                    // +8: tag, 0xc for a child list
    char pad_c[4];
    PasLeaf *field_10;                              // +0x10: next leaf of the list
    char pad_14[0x24];
    tagPAS *children;                               // +0x38
};

struct tagPAS {
    tagPAS *next;                                   // +0
    PasLeaf *leaves;                                // +4
};

extern __declspec(thread) Tuple *tls_7ac;            // free SymTuples
extern __declspec(thread) Tuple *tls_7fc;            // free OpTuples
extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) unsigned char tls_dde0;
extern __declspec(thread) unsigned short tls_dcbc;
extern __declspec(thread) Tuple *tls_de40;           // the most recently created expression tuple

extern const unsigned __int64 BIT_masks[];          // ?BIT_masks@@3QB_KB

extern char SymTuple_vftable[];                     // ??_7SymTuple@@6B@
extern char OpTuple_vftable[];                      // ??_7OpTuple@@6B@

void *__cdecl memset(void *, int, unsigned);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *kill);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);
tagPAS *__fastcall ItfGetPas(unsigned index);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall GCSetPtrRefTuple(Tuple *t);
void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *src);
void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
void __fastcall SymFree(tagSYM *sym);
Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall MapOpcode(unsigned long op);

// Tuple::line and field_22 share the 32-bit word at +0x20, which the code reads whole.
static __forceinline int &word20(Tuple *t)
{
    return *(int *)&t->line;
}

// @ 0x100a6410 open 74% frame: the original aligns the frame with and esp,-8 and keeps the tuple, symbol and hash temporaries in different stack slots; this build keeps them in registers and places the profile's cold blocks differently
void __fastcall GoptRehashDst(tagSYM *sym, Tuple *t, TupleType type, unsigned char flag)
{
    Tuple *dst = t->dst;

    for (Tuple *leaf = sym->field_1c->first; leaf; leaf = leaf->next) {
        unsigned bit = 1u << leaf->kind;
        if (bit & 6) {
            tagSYM *lsym = leaf->sym;
            SymKillNode *p = lsym->field_3c;
            while (p && p->sym != sym)
                p = p->next;
            if (!p)
                HshInsertKill(lsym, sym);
            continue;
        }
        if (bit & 0x60) {
            tagSYM *lsym = leaf->sym;
            SymKillNode *p = lsym->field_3c;
            while (p && p->sym != sym)
                p = p->next;
            if (!p)
                HshInsertKill(lsym, sym);
            continue;
        }
        if (leaf->kind != 0xb)
            continue;
        tagPAS *pas = ItfGetPas((unsigned)leaf->sym);
        tagPAS *parent = 0;
        while (pas) {
            PasLeaf *pl = pas->leaves;
            if (pl->field_8 == 0xc) {
                parent = pas;
                pas = pl->children;
                if (!pas) {
                    pas = parent->next;
                    continue;
                }
                pl = pas->leaves;
            }
            for (PasLeaf *q = pl; q; q = q->field_10)
                HshAddToKillList((tagSYM *)q, sym);
            pas = pas->next;
            if (!pas) {
                if (!parent)
                    break;
                pas = parent->next;
                parent = 0;
            }
        }
    }

    if (dst->sym == sym)
        return;

    // A new symbol tuple for the rehashed destination.
    Tuple *nt = tls_7ac;
    if (nt) {
        tls_7ac = nt->next;
        memset(nt, 0, 0x2c);
    } else {
        nt = (Tuple *)getmem(0, 0x2c);
    }
    nt->field_e |= 1;
    nt->kind = 2;
    *(void **)nt = SymTuple_vftable;
    nt->type = type;
    nt->opcode = 0x4fc;
    nt->sym = sym;
    if (dst->sym->field_a & 0x40) {
        nt->set_isGcPtrRef(1);
        sym->field_a |= 0x40;
    }

    Tuple *target = dst;
    if (((1u << dst->kind) & 6) && dst->sym->field_18) {
        // The destination is a register whose value is already used: rehash that use.
        tagSYM *toFree = (tagSYM *)dst->sym->field_c;
        Tuple *found = Tuple::FindUseSym(t, dst->sym, &t);
        Tuple *use = Tuple::UseLeaf(nt);
        use->next = dst->next;
        dst->next = use;
        Tuple::UnlinkDst(t, dst);
        if (((1u << use->kind) & 0x60) && !(use->operandFlags & 0x8000))
            AppendSrcMemRefRegs(t, use);
        GCSetPtrRefTuple(t);
        Tuple::Free(dst);
        TupleType savedType = t->type;
        Tuple *r = Tuple::ReplaceAndUnlinkSrc(t, found, nt);
        Tuple::Free(t);
        ChangeLeafType(r, savedType);
        if (!toFree->field_3c && !toFree->field_48)
            SymFree(toFree);
        return;
    }

    tagSYM *dstSym = dst->sym;
    // One frame slot holds a symbol early and a tuple later: the original reuses it.
    union { tagSYM *sym; Tuple *tuple; } cur;
    cur.sym = nt->sym;
    Tuple *where = t;

    if (dstSym->field_3a & 2) {
        if (!(cur.sym->field_3a & 2) && tls_dd8c &&
            !SbvTestBit(tls_dd8c, dstSym->field_20)) {
            if (tls_dde0)
                cur.sym->field_3a |= 2;
            SbvSetBit(tls_dd94, dstSym->field_20);
        }
    } else if (tls_dd94 && LoptIsRegionConstant(dst)) {
        unsigned v = cur.sym->field_20;
        if (!SbvTestBit(tls_dd8c, v)) {
            if (tls_dde0)
                cur.sym->field_3a |= 2;
            SbvSetBit(tls_dd94, v);
        }
    }

    if (flag) {
        Tuple *n = t->next;
        if (n->opcode == 0x510) {
            Tuple *nd = n->dst;
            if (((1u << nd->kind) & 6) && !Tuple::CmpLeafs(dst, n->src)) {
                if (!QuerySideEffectDst(nd)) {
                    Tuple::ReplaceSrc(n, n->src, nt);
                    HshEnterAssign(n, 1);
                    cur.tuple = nd;
                    where = n;
                    target = n;
                }
            }
        }
    }

    // The operation tuple that stands for the new expression.
    Tuple *node = tls_7fc;
    if (node) {
        tls_7fc = node->next;
        memset(node, 0, 0x40);
    } else {
        node = (Tuple *)getmem(0, 0x40);
    }
    node->field_e |= 1;
    node->kind = 0xc;
    *(void **)node = OpTuple_vftable;
    node->flags |= 1;
    node->type = type;
    node->opcode = MapOpcode(0x510);
    Tuple *nd = dst;
    if ((1u << nd->kind) & 0xffe) {
        if (nd->operandFlags & 0x40) {
            nd = Tuple::Copy(nd, 0);
            nd->operandFlags |= 0x40;
        } else {
            nd->operandFlags |= 0x40;
        }
    }
    node->dst = nd;

    Tuple *s = cur.tuple;
    if ((1u << s->kind) & 0xffe) {
        if (s->operandFlags & 0x40) {
            s = Tuple::Copy(s, 0);
            s->operandFlags |= 0x40;
        } else {
            s->operandFlags |= 0x40;
        }
    }
    node->src = s;
    if ((((unsigned short)nd->type.bits ^ (unsigned short)s->type.bits) & 0xfff) == 0) {
        if (word20(nd) == 0)
            word20(nd) = word20(s);
    }
    AppendSrcInstrMemRefRegs(node);
    Tuple::InsertAfter(where, node);
    node->line = tls_dcbc;
    GCSetPtrRefTuple(node);

    Tuple *u = Tuple::UseLeaf(nt);
    u->next = target->next;
    target->next = u;
    Tuple::UnlinkDst(t, target);
    if (((1u << u->kind) & 0x60) && !(u->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, u);
    GCSetPtrRefTuple(t);
    Tuple::Free(target);
    HshEnterAssign(node, 1);
    tls_de40 = t->next;

    nd = node->dst;
    Tuple *ns = node->src;
    if (((1u << nd->kind) & 6) && nd->sym->field_8 == 3 && nd->sym->field_18 == 0 &&
        ((1u << ns->kind) & 6) && ns->sym->field_8 == 3 && ns->sym->field_18 == 0) {
        if (*(unsigned char *)((char *)nd->sym->field_c + 0xb) & 4)
            *(unsigned char *)((char *)ns->sym->field_c + 0xb) |= 4;
    }

    if (t->opcode >= 0x53f) {
        if (t->opcode == 0x540 || t->opcode <= 0x544)
            ((unsigned char *)target)[0x25] = 1;
    }

    unsigned bit = 1u << nd->kind;
    if (!(bit & 6))
        return;
    tagSYM *dsym = nd->sym;
    if (!dsym->field_1c)
        return;
    BvList *bv = dsym->field_48;
    if (!bv)
        return;
    unsigned base = sym->field_20 & 0xffffffc0;
    BvNode *e = bv->head;
    for (;;) {
        if (!e)
            return;
        if (e->base >= base) {
            if (e->base != base)
                return;
            break;
        }
        e = e->next;
    }
    unsigned idx = sym->field_20 & 0x3f;
    unsigned __int64 mask = BIT_masks[idx];
    if (((unsigned)mask & e->mask_4) | ((unsigned)(mask >> 32) & e->mask_8)) {
        if (Tuple::FindSrcSym(nt, dsym))
            ((unsigned char *)target)[0x25] = 0xe;
    }
}

// ---------------------------------------------------------------------------
// GoptRehashLexicalHelper: rehash the expression of one instruction into the
// value hash table.
// ---------------------------------------------------------------------------

struct tagHASHENTRY {
    char pad_0[0x10];
    tagSYM *field_10;                               // the symbol the entry chains
};

struct tagINTR_INFO {
    unsigned field_0;
    char pad_4[0x14];
};

extern TupleType g_103e7930;                        // the type a constant gets
extern const tagINTR_INFO Intrin_attrs[];            // ?Intrin_attrs@@3QBUtagINTR_INFO@@B
extern __declspec(thread) unsigned char tls_0[0x13000];

#define TLS_E2B4 ((Tuple **)(tls_0 + 0xe2b4))        // the source operands of the key being made
#define TLS_DE08 (*(tagBV **)(tls_0 + 0xde08))
#define TLS_DE0C (*(tagBV **)(tls_0 + 0xde0c))
#define TLS_DE4C (*(unsigned *)(tls_0 + 0xde4c))
#define TLS_EABC (*(void **)(tls_0 + 0xeabc))

void __cdecl HshMakeSrcList(unsigned count, ...);
Tuple *__cdecl HshEnterSrcList(unsigned count, ...);
unsigned __fastcall HshGetLeafVal(Tuple *t);
tagHASHENTRY *__fastcall HshFindEntry(unsigned hash, unsigned long opcode, TupleType type);
tagHASHENTRY *__fastcall HshInsertEntry(unsigned hash, unsigned long opcode, TupleType type);
tagSYM *__fastcall HshEnterAssertion(unsigned long opcode, TupleType type, Tuple *a);
tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
tagSYM *__fastcall HshEnter(unsigned long key, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall HshOperand(Tuple *t);
Tuple *__fastcall MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall HshEnterArgList(Tuple *t);
Tuple *__fastcall GoptConvertConstant(Tuple *t, TupleType type);
void __fastcall HshUpdateKillLists(tagSYM *sym);
void __fastcall SbvMinus(tagBV *dst, tagBV *src);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
void __fastcall GoptKillExpr(Tuple *a, Tuple *b);
void __fastcall AddIndir(void *set, Tuple *t);
void __fastcall ChangeSDSUtoSDMU(Tuple *t);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
unsigned char __fastcall MscCanCSEIntrin(Tuple *t);
unsigned char __fastcall MscWantToCSEIntrin(Tuple *t);
unsigned long __fastcall HshGetAssertionOpcode(unsigned char condition);

// @ 0x100a5840 open 74% frame: the original aligns the frame and splits the leaf-selection and assertion paths into blocks this build merges; the hash-chain walk and the node pools are reproduced but the profile's block placement is not
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d)
{
    unsigned one = 1;

    // Memory operands of the sources and of the destinations are rehashed first.
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (!((one << leaf->kind) & 0x60))
            continue;
        TupleType type = leaf->type;
        Tuple *k = Tuple::MakeIntConst(g_103e7930, leaf->field_28);
        HshMakeSrcList(2, leaf->src, k);
        tagSYM *h = HshEnterLocal(0x4fe, type);
        if (!(k->operandFlags & 0x40))
            Tuple::Free(k);
        if (leaf->sym != h) {
            HshAddToKillList(((Tuple *)leaf->src)->sym, h);
            AddIndir(TLS_EABC, leaf);
        }
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (!((one << leaf->kind) & 0x60))
            continue;
        TupleType type = leaf->type;
        Tuple *k = Tuple::MakeIntConst(g_103e7930, leaf->field_28);
        tagSYM *h = HshEnter(0x4fe, type, leaf->src, k);
        if (!(k->operandFlags & 0x40))
            Tuple::Free(k);
        if (leaf->sym != h) {
            HshAddToKillList(((Tuple *)leaf->src)->sym, h);
            AddIndir(TLS_EABC, leaf);
        }
    }

    switch (t->kind) {
    case 0xd:
    case 0xe: {
        Tuple *dst = t->dst;
        if (!dst)
            return;
        if (!((one << dst->kind) & 6))
            return;
        if (!dst->sym->field_18)
            return;
        Tuple *use;
        FindUse(t, &use);
        if (!(use->operandFlags & 0x80))
            return;
        ChangeSDSUtoSDMU(t);
        return;
    }

    case 0x12: {
        unsigned attrs = Intrin_attrs[t->intrinNum].field_0;
        if (!((attrs & 0x40) || MscCanCSEIntrin(t)))
            return;
        if (!MscWantToCSEIntrin(t))
            return;
        Tuple *dst = t->dst;
        if (!dst)
            return;
        if (QuerySideEffectDst(dst))
            return;
        tagSYM *h = (tagSYM *)HshEnterArgList(t);
        GoptRehashDst(h, t, t->type, b);
        return;
    }

    case 0xc:
    default:
        break;
    }

    if (t->kind != 0xc)
        return;

    if (t->opcode == 0x50d)
        return;

    if (t->opcode == 0x510) {
        if (c) {
            Tuple *dst = t->dst;
            if (((one << dst->kind) & 6) && dst->sym->field_18) {
                Tuple *use;
                FindUse(t, &use);
                Tuple *opnd = HshOperand(t->src);
                Tuple *hs = MakeHshSym(0x51a, t->type, opnd, 0);
                ReplaceDst(t, t->dst, hs);
                Tuple *r = Tuple::ReplaceSrc(opnd, use, hs);
                ChangeLeafType(r, use->type);
                if ((tagSYM *)hs->field_24 != r->sym) {
                    void *p = *(void **)((char *)r->sym + 0x1c);
                    *(void **)((char *)hs->field_24 + 0x1c) = p;
                }
                tagSYM *x = (tagSYM *)dst->sym->field_c;
                if (!x->field_3c && !x->field_48)
                    SymFree(x);
            }
        }
        HshEnterAssign(t, 1);
        HshUpdateKillLists(t->dst->sym);
        return;
    }

    if (t->opcode == 0x53e) {
        if (t->field_2c)
            return;
        HshMakeSrcList(2, t->src, t->src->next);
        tagSYM *h = HshEnterLocal(0x53e, t->type);
        t->field_2c = (int)h;
        return;
    }

    if (QuerySideEffectHelper(t, 1))
        return;

    if (t->opcode == 0x53d) {
        if (t->field_2c) {
            Tuple *use;
            Tuple::FindUseSym(t, t->dst->sym, &use);
            unsigned char code = use->kind == 0x10 ? (unsigned char)use->field_3c
                                                  : (use->condition & 0x1f);
            unsigned long op = HshGetAssertionOpcode(code);
            Tuple *n = t->src->next;
            tagSYM *h;
            if (op < 0x53f || op > 0x544) {
                HshMakeSrcList(2, t->src, n);
                h = HshEnterLocal(op, t->type);
            } else {
                h = HshEnterAssertion(op, t->type, n);
            }
            t->field_2c = (int)h;
            return;
        }
        Tuple *use;
        FindUse(t, &use);
        if (QuerySideEffectHelper(use, 1))
            return;
        unsigned long op = HshGetAssertionOpcode((unsigned char)use->field_3c);
        GoptRehashDst((tagSYM *)HshEnterSrcList(6, (Tuple *)use->type.bits,
                                      HshOperand(t->src),
                                      HshOperand(t->src->next),
                                      HshOperand(t->dst),
                                      HshOperand(t->dst->next),
                                      Tuple::MakeIntConst(g_103e7930, use->field_3c)),
                      t, t->type, b);
        return;
    }

    Tuple *dst = t->dst;
    if (((one << dst->kind) & 6) && dst->sym->field_18 && !a)
        return;

    if (t->opcode == 0x52d) {
        TupleType dt = dst->type;
        if ((dt.bits & 0x1f000) == 0x1000) {
            Tuple *s = t->src;
            Tuple *leaf = s->next;
            if (leaf->kind == 7) {
                int lo = leaf->field_28;
                int hi = leaf->field_2c;
                leaf->field_28 = -lo;
                leaf->field_2c = -(hi + (lo != 0));
                GoptConvertConstant(leaf, t->type);
                t->opcode = (int)MapOpcode(0x52c);
            }
        }
    }

    Tuple *s = t->src;
    TupleType typ = dst->type;
    Tuple *prev = 0;
    if (s) {
        for (;;) {
            unsigned k = s->kind;
            if (k == 2) {
                if (s->operandFlags & 0x80)
                    break;
            } else if (k == 1) {
                if (s->operandFlags & 0x80)
                    break;
            } else if (k != 6 && k > 8) {
                break;
            }
            prev = s;
            s = s->next;
            if (!s)
                break;
            k = s->kind;
            if (k == 7)
                break;
            if (k == 2) {
                if (!(s->operandFlags & 0x80))
                    break;
            } else if (k == 1) {
                if (!(s->operandFlags & 0x80))
                    break;
            } else if (k <= 8) {
                break;
            } else {
                s = 0;
                break;
            }
        }
    }

    tagSYM *hsym;
    if (t->opcode >= 0x53f && t->opcode <= 0x544) {
        hsym = HshEnterAssertion(t->opcode, typ, prev);
    } else {
        HshMakeSrcList(2, prev, s);
        unsigned hash = (unsigned)((unsigned long)typ.bits & 0xfff) + (unsigned)t->opcode;
        for (unsigned i = 0; TLS_E2B4[i]; i++)
            hash += HshGetLeafVal(TLS_E2B4[i]);
        unsigned slot = hash % 0x65;
        tagHASHENTRY *e = HshFindEntry(slot, t->opcode, typ);
        if (!e)
            e = HshInsertEntry(slot, t->opcode, typ);
        tagSYM *h = e->field_10;
        h->field_1c = (SymDefList *)e;
        hsym = e->field_10;
    }

    tagSYM *dstSym = t->dst->sym;
    GoptRehashDst(hsym, t, typ, b);
    if (!d)
        return;
    if (t->dst->sym == dstSym)
        return;
    if (!dstSym->field_48)
        return;
    if (dstSym->field_50 == TLS_DE4C)
        return;
    SbvMinus(TLS_DE08, (tagBV *)dstSym->field_48);
    if (TLS_DE0C)
        SbvOr(TLS_DE0C, (tagBV *)dstSym->field_48);
    Tuple *first = (Tuple *)dstSym->field_c;
    dstSym->field_50 = TLS_DE4C;
    if (!first)
        return;
    for (SymChain *q = (SymChain *)first; q; q = q->next) {
        if (q != (SymChain *)dstSym &&
            q->field_28 < dstSym->field_24 + dstSym->field_28 &&
            dstSym->field_28 < q->field_24 + q->field_28)
            GoptKillExpr((Tuple *)q, first);
    }
}

// ---------------------------------------------------------------------------
// GdfCalcAvail: the availability sets of a range of basic blocks (globdf.obj).
// ---------------------------------------------------------------------------

struct tagBV {
    BvNode *head;                                   // +0
    signed char width;                              // +4: the node size class
};

struct tagBLOCK {
    tagBLOCK *next;                                 // +0
    char pad_4[4];
    void *field_8;                                  // +8: a chain of instructions
    char pad_c[4];
    void *field_c;                                  // +0xc: a chain
    char pad_10[8];
    unsigned field_18;                              // +0x18: flags
    char pad_1c[0x28];
    tagBV *field_44;                                // +0x44
    tagBV *field_48;                                // +0x48
    char pad_4c[4];
    tagBV *field_50;                                // +0x50
    tagBV *field_54;                                // +0x54
    char pad_58[0x54];
    void *field_ac;                                 // +0xac
    char pad_b0[8];
    int field_b8;                                   // +0xb8
};

// A node of one of the chains an instruction keeps.
struct AvailNode {
    AvailNode *next;                                // +0
    char pad_4[8];
    AvailNode *field_c;                             // +0xc
    char pad_10[0xa8];
    int field_b8;                                   // +0xb8
};

// An instruction of a block's chain.
struct InstrNode {
    InstrNode *next;                                // +0
    char pad_4[4];
    tagBLOCK *field_8;                              // +8
};

BvNode *__fastcall SbvAlloc(tagBV *bv);
void __fastcall SbvFreeNode(tagBV *bv, BvNode *node);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
void __fastcall SbvAnd(tagBV *dst, tagBV *src);
void __fastcall SbvSetAll(tagBV *dst, void *sym);
tagBV *__fastcall BvAllocPbv(int pool);

// @ 0x100d5210 open 53% frame: the block walk, the copy/and of the availability sets and the in-place minus/union merges are there; several of the original's node-pool loops are only approximated, and it keeps different values in the frame
void __fastcall GdfCalcAvail(tagBLOCK *a, tagBLOCK *b)
{
    tagBLOCK *end = b->next;

    for (tagBLOCK *p = a; p != end; p = p->next) {
        if (!p->field_ac)
            continue;
        if (((unsigned char *)p->field_ac)[0x4c] & 1)
            continue;
        AvailNode *q = (AvailNode *)p->field_c;
        if (!q)
            continue;
        for (;;) {
            AvailNode *m = q->field_c;
            if (p->field_b8 <= m->field_b8) {
                SbvSetAll(p->field_54, **(void ***)(tls_0 + 0x11534));
                break;
            }
            q = q->next;
            if (!q)
                break;
        }
    }

    unsigned char changed;
    tagBLOCK *p;
    do {
        changed = 0;
        for (p = a; p != end; p = p->next) {
            if (p->field_8 && !(p->field_18 & 0x100000)) {
                int firstTime = 1;
                for (InstrNode *q = (InstrNode *)p->field_8; q; q = q->next) {
                    tagBV *src = q->field_8->field_54;
                    if (firstTime) {
                        SbvCopy(p->field_50, src);
                        firstTime = 0;
                    } else {
                        SbvAnd(p->field_50, src);
                    }
                }
            }

            // The old chain is kept to see whether the merge changed anything.
            BvNode *old = p->field_54->head;
            if (changed) {
                // Merge field_50 into field_54, copying nodes that are missing.
                BvNode *d = p->field_54->head;
                BvNode *prev = 0;
                for (BvNode *s = p->field_50->head; s; s = s->next) {
                    if (!d) {
                        unsigned id = (unsigned char)p->field_54->width;
                        unsigned char *pool = tls_0 + 8;
                        if (!*(BvNode **)(pool + 0x450 + id * 4)) {
                            // Carve a chunk of nine nodes for this size class.
                            unsigned char *chunk = (unsigned char *)getmem(id, 0xa0);
                            BvNode *first = (BvNode *)(chunk + 0x10);
                            BvNode *last = (BvNode *)(chunk + 0x90);
                            *(BvNode **)(pool + 0x448 + id * 4) = first;
                            if (first < last) {
                                for (BvNode *n = first; n < last; n = n->next)
                                    n->next = (BvNode *)((char *)n + 0x10);
                            }
                            *(BvNode **)(pool + 0x504 + id * 4) = last;
                            last->next = 0;
                        }
                        d = SbvAlloc(p->field_54);
                        if (prev)
                            prev->next = d;
                        else
                            p->field_54->head = d;
                    }
                    d->base = s->base;
                    d->mask_4 = s->mask_4;
                    d->mask_8 = s->mask_8;
                    prev = d;
                    d = d->next;
                }
                // field_54 -= field_48
                BvNode *d3 = p->field_54->head;
                BvNode *s3 = (BvNode *)p->field_48;
                while (d3 && s3) {
                    if (d3->base < s3->base) {
                        d3 = d3->next;
                    } else if (d3->base == s3->base) {
                        d3->mask_4 &= ~s3->mask_4;
                        d3->mask_8 &= ~s3->mask_8;
                        s3 = s3->next;
                        if (!(d3->mask_4 | d3->mask_8)) {
                            BvNode *dead = d3;
                            d3 = d3->next;
                            SbvFreeNode(p->field_54, dead);
                        } else {
                            d3 = d3->next;
                        }
                    } else {
                        s3 = s3->next;
                    }
                }
                // field_54 |= field_44
                BvNode **link3 = &p->field_54->head;
                BvNode *d4 = *link3;
                for (BvNode *s4 = (BvNode *)p->field_44; s4; s4 = s4->next) {
                    if (!d4) {
                        for (; s4; s4 = s4->next) {
                            BvNode *n = SbvAlloc(p->field_54);
                            n->base = s4->base;
                            n->mask_4 = s4->mask_4;
                            n->mask_8 = s4->mask_8;
                            *link3 = n;
                            link3 = &n->next;
                        }
                        break;
                    }
                    if (s4->base < d4->base) {
                        BvNode *n = SbvAlloc(p->field_54);
                        n->base = s4->base;
                        n->next = d4;
                        *link3 = n;
                        n->mask_4 |= s4->mask_4;
                        n->mask_8 |= s4->mask_8;
                        link3 = &n->next;
                    } else if (s4->base == d4->base) {
                        d4->mask_4 |= s4->mask_4;
                        d4->mask_8 |= s4->mask_8;
                        link3 = &d4->next;
                        d4 = d4->next;
                    } else {
                        link3 = &d4->next;
                        d4 = d4->next;
                    }
                }
            } else {
                // field_54 -= field_48
                BvNode *d = p->field_54->head;
                BvNode *s = (BvNode *)p->field_48;
                while (d && s) {
                    if (d->base < s->base) {
                        d = d->next;
                    } else if (d->base == s->base) {
                        d->mask_4 &= ~s->mask_4;
                        d->mask_8 &= ~s->mask_8;
                        s = s->next;
                        if (!(d->mask_4 | d->mask_8)) {
                            BvNode *dead = d;
                            d = d->next;
                            SbvFreeNode(p->field_54, dead);
                        } else {
                            d = d->next;
                        }
                    } else {
                        s = s->next;
                    }
                }
                // field_54 |= field_44
                BvNode **link = &p->field_54->head;
                BvNode *d2 = *link;
                for (BvNode *s2 = (BvNode *)p->field_44; s2; s2 = s2->next) {
                    if (!d2) {
                        for (; s2; s2 = s2->next) {
                            BvNode *n = SbvAlloc(p->field_54);
                            n->base = s2->base;
                            n->mask_4 = s2->mask_4;
                            n->mask_8 = s2->mask_8;
                            *link = n;
                            link = &n->next;
                        }
                        break;
                    }
                    if (s2->base < d2->base) {
                        BvNode *n = SbvAlloc(p->field_54);
                        n->base = s2->base;
                        n->next = d2;
                        *link = n;
                        n->mask_4 |= s2->mask_4;
                        n->mask_8 |= s2->mask_8;
                        link = &n->next;
                    } else if (s2->base == d2->base) {
                        d2->mask_4 |= s2->mask_4;
                        d2->mask_8 |= s2->mask_8;
                        link = &d2->next;
                        d2 = d2->next;
                    } else {
                        link = &d2->next;
                        d2 = d2->next;
                    }
                }
            }

            // Compare the merged chain with the old one.
            BvNode *n = p->field_54->head;
            BvNode *o = old;
            for (;;) {
                if (!n) {
                    if (o)
                        changed = 1;
                    break;
                }
                if (!o || n->base != o->base || n->mask_4 != o->mask_4 || n->mask_8 != o->mask_8) {
                    changed = 1;
                    break;
                }
                n = n->next;
                o = o->next;
            }

            // Return the old chain to the free lists.
            if (old) {
                unsigned id = ((unsigned char *)old)[4];
                if (!*(BvNode **)(tls_0 + 0x450 + id * 4)) {
                    *(BvNode **)(tls_0 + 0x450 + id * 4) = old;
                } else {
                    BvNode *tail = *(BvNode **)(tls_0 + 0x50c + id * 4);
                    tail->next = old;
                }
                BvNode *q = old;
                while (q->next) {
                    if (!q->next->next) {
                        *(BvNode **)(tls_0 + 0x50c + id * 4) = q;
                        break;
                    }
                    q = q->next;
                }
                old->base = 0;
                *(BvNode **)(tls_0 + 0x5c8 + id * 4) = old;
            }
        }
    } while (changed);
}
