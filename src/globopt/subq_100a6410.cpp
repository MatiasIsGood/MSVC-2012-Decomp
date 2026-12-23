// globopt: rehash the destination of an SSA definition.
// @ 0x100a6410 open 56% partial: 1886-byte function approximated path by path from the listing (SymTuple/OpTuple hash handling); several inlined blocks and the 8-aligned frame not reproduced 56%
#include "tuple.h"

struct tagSYMBOL {
    char pad_0[0xb];
    unsigned char field_b;      // 0xb
};
struct tagBV;
struct tagHSHENTRY {
    void *field_0;
    int opcode;
    void *field_8;
    Tuple *target;              // 0xc
};

struct tagSYM {
    TupleType type;             // 0
    tagSYMBOL *symbol;          // 4
    unsigned char storage;      // 8
    unsigned char field_9;
    unsigned char field_a;      // a
    unsigned char field_b;
    tagSYM *root;               // c
    tagSYM *nextEquiv;          // 0x10
    int field_14;
    Tuple *definition;          // 0x18
    tagHSHENTRY *value;         // 0x1c
    unsigned long number;       // 0x20
    int size;                   // 0x24
    int offset;                 // 0x28
    char pad_2c[0xe];
    unsigned short field_3a;    // 0x3a
    tagHSHENTRY *field_3c;       // 0x3c
    char pad_40[8];
    void *field_48;             // 0x48
};

struct GoptTls {
    char pad_0[0x7ac];
    Tuple *freeTuples;          // 0x7ac
    char pad_7b0[0x7fc - 0x7b0];
    void *freeOpTuples;          // 0x7fc
    char pad_800[0xdcbc - 0x800];
    unsigned short field_dcbc;  // 0xdcbc
    char pad_dcbe[0xdd8c - 0xdcbe];
    tagBV *field_dd8c;          // 0xdd8c
    tagBV *field_dd94;          // 0xdd94
    char pad_dd98[0xdde0 - 0xdd98];
    unsigned char field_dde0;   // 0xdde0
    char pad_dde1[0xde40 - 0xdde1];
    void *field_de40;           // 0xde40
};
extern __declspec(thread) GoptTls tls_0;

#pragma warning(disable: 4483)
extern char __identifier("??_7SymTuple@@6B@")[];
extern char __identifier("??_7OpTuple@@6B@")[];
extern const unsigned long RegAttrib[];
extern int BIT_masks[64];
extern int g_100013b4[64];

void *getmem(unsigned pool, unsigned size);
void *memset(void *dst, int c, unsigned n);

Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
Tuple *__fastcall UseLeaf(Tuple *t);
void __fastcall UnlinkDst(Tuple *t, Tuple *dst);
void __fastcall GCSetPtrRefTuple(Tuple *t);
void __fastcall ChangeLeafType(Tuple *t, TupleType type);
void __fastcall SymFree(tagSYM *sym);
void __fastcall HshInsertKill(tagSYM *sym, tagSYM *other);
void __fastcall HshEnterAssign(tagHSHENTRY *entry, unsigned char flag);
void __fastcall AppendSrcInstrMemRefRegs(Tuple *t, Tuple *src);
void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *src);
unsigned long __fastcall MapOpcode(unsigned long opcode);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall ItfGetPas(Tuple *t);
void __fastcall HshAddToKillList(tagHSHENTRY *entry, tagSYM *sym);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall set_isGcPtrRef(Tuple *t, unsigned char v);

extern void (__fastcall *InsertAfter)(Tuple *, Tuple *);

void __fastcall GoptRehashDst(tagSYM *sym, Tuple *t, TupleType type, unsigned char flag)
{
    Tuple *dst = t->dst;

    Tuple *s = sym->value->target;
    for (; s; s = s->next) {
        if (((1 << s->kind) & 6) != 0)
            break;
        if (((1 << s->kind) & 0x60) != 0)
            break;
        if (s->kind == 0xb)
            break;
    }
    if (s && s->kind == 0xb) {
        void *pas = ItfGetPas((Tuple *)s->sym);
        tagSYM *found = 0;
        if (pas) {
            tagHSHENTRY *q = *(tagHSHENTRY **)((char *)pas + 4);
            while (q) {
                if (q->opcode == 0xc) {
                    found = (tagSYM *)q;
                    break;
                }
                HshAddToKillList(q, sym);
                q = (tagHSHENTRY *)q->field_0;
            }
            if (!q) {
                void *nx = *(void **)pas;
                while (nx) {
                    q = *(tagHSHENTRY **)((char *)nx + 4);
                    while (q) {
                        if (q->opcode == 0xc)
                            break;
                        HshAddToKillList(q, sym);
                        q = (tagHSHENTRY *)q->field_0;
                    }
                    nx = *(void **)nx;
                }
            }
        }
        if (found)
            HshAddToKillList((tagHSHENTRY *)found, sym);
        return;
    }
    if (dst->sym == sym)
        return;

    Tuple *tuple = tls_0.freeTuples;
    if (!tuple) {
        tuple = (Tuple *)getmem(0, 0x2c);
    } else {
        tls_0.freeTuples = (Tuple *)tuple->next;
    }
    memset(tuple, 0, 0x2c);
    tuple->flags |= 1;
    tuple->kind = 2;
    *(void **)tuple = (void *)__identifier("??_7SymTuple@@6B@");
    tuple->type = type;
    tuple->opcode = 0x4fc;
    tuple->sym = sym;
    if (dst->sym->field_a & 0x40)
        set_isGcPtrRef(tuple, 1);

    if (((1 << dst->kind) & 6) != 0 && dst->sym->definition != 0) {
        tagSYM *defSym = dst->sym->root;
        Tuple *found;
        Tuple *use = Tuple::FindUseSym(t, defSym, &found);
        Tuple *newLeaf = Tuple::UseLeaf(tuple);
        newLeaf->next = use->next;
        Tuple::UnlinkDst(t, use);
        use->next = newLeaf;
        if (((1 << newLeaf->kind) & 0x60) == 0)
            GCSetPtrRefTuple(t);
        Tuple::Free(use);
        Tuple *s2 = (Tuple *)dst->sym;
        Tuple::ReplaceAndUnlinkSrc(t, s2, tuple);
        Tuple::Free(s2);
        ChangeLeafType(t, s2->type);
        if (defSym->field_3c == 0 && defSym->field_48 == 0)
            SymFree(defSym);
        return;
    }

    // The symbol's hash chain: insert a kill entry when the symbol is not in it yet.
    tagSYM *dsym = dst->sym;
    tagHSHENTRY *h = dsym->field_3c;
    while (h) {
        if (h->opcode == (int)sym)
            break;
        h = (tagHSHENTRY *)h->field_0;
    }
    if (!h)
        HshInsertKill(dsym, sym);

    // Rebuild the assignment's operands and enter it in the hash table.
    tagSYM *ssym = (tagSYM *)s->sym;
    tagHSHENTRY *entry = (tagHSHENTRY *)tuple->sym;
    if ((ssym->field_3a & 2) && tls_0.field_dd94) {
        unsigned long bit = ssym->number;
        if (!SbvTestBit(tls_0.field_dd8c, bit)) {
            if (tls_0.field_dde0) {
                ssym->field_3a |= 2;
                SbvSetBit(tls_0.field_dd94, bit);
            }
        }
    }
    Tuple *op = (Tuple *)getmem(0, 0x40);
    memset(op, 0, 0x40);
    op->flags |= 1;
    op->kind = 0xc;
    *(void **)op = (void *)__identifier("??_7OpTuple@@6B@");
    op->operandFlags |= 1;
    op->opcode = MapOpcode(0x510);
    op->type = type;

    if (((1 << s->kind) & 0xffe) != 0) {
        if ((s->operandFlags & 0x40) == 0) {
            Tuple *copy = Tuple::Copy(s, 0);
            copy->operandFlags |= 0x40;
            op->dst = copy;
        }
    }
    if (((1 << dst->kind) & 0xffe) != 0) {
        if ((dst->operandFlags & 0x40) != 0)
            return;
        dst->operandFlags |= 0x40;
    }
    op->src = dst;
    if (((dst->type.bits ^ s->type.bits) & 0xfff) == 0 && *(int *)&dst->line == 0) {
        *(int *)&dst->line = *(int *)&s->line;
        AppendSrcInstrMemRefRegs(op, dst);
    }
    if (InsertAfter)
        InsertAfter(tuple, op);
    tls_0.field_dcbc = 0;
    GCSetPtrRefTuple(op);
    Tuple *leaf2 = Tuple::UseLeaf(entry->target);
    leaf2->next = tuple->next;
    Tuple::UnlinkDst(t, tuple);
    tuple->next = leaf2;
    if (((1 << leaf2->kind) & 0x60) == 0)
        GCSetPtrRefTuple(t);
    Tuple::Free(tuple);
    HshEnterAssign(entry, 1);
    tls_0.field_de40 = t->next;
    Tuple *tupDst = t->dst;
    Tuple *tupSrc = t->src;
    unsigned char k1 = tupDst->kind;
    if (((1 << k1) & 6) != 0 && tupDst->sym->storage == 3 && tupDst->sym->definition == 0
        && ((1 << tupSrc->kind) & 6) != 0 && tupSrc->sym->storage == 3 && tupSrc->sym->definition == 0
        && (tupDst->sym->symbol->field_b & 4) == 0) {
        if (tupDst->opcode < 0x53f) {
            if (tupDst->opcode == 0x540) {
                ((char *)tupDst)[0x25] = 1;
            } else if (!LoptIsRegionConstant(tupDst)) {
                // fall through to the ordinary assignment
            } else {
                return;
            }
        }
    }
    Tuple *m = tupSrc;
    if (tupDst->sym->field_3c || tupDst->sym->field_48 == 0) {
        if (tupDst->sym->field_48) {
            int bits = tupDst->sym->number & 0xffffffc0;
            for (tagHSHENTRY *q = (tagHSHENTRY *)tupDst->sym->field_48; q; q = (tagHSHENTRY *)q->field_0) {
                if ((int)q->field_0 >= bits) {
                    int m1 = BIT_masks[tupDst->sym->number & 0x3f] & (int)q->field_8;
                    int m2 = g_100013b4[tupDst->sym->number & 0x3f] & *((int *)q + 2);
                    if ((m1 | m2) != 0 && Tuple::FindSrcSym(t, (tagSYM *)m) != 0) {
                        ((char *)tupSrc)[0x25] = 0xe;
                        return;
                    }
                }
            }
        }
    }
}
