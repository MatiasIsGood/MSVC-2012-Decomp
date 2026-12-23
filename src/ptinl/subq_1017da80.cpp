// @ 0x1017da80 open 78% regalloc: first half reconstructed from the 2005 reference; the opcode range check, symbol kind tests and the tTrue/tFalse insertion differ in layout and registers (500 vs 522 hot bytes)
// PtInlPropAssertion: propagates the assertion of a compare along the edge it guards,
// inserting the implied compare into taken/not-taken blocks with a single predecessor.
#include "tuple.h"

struct tagBV;
struct tagEDGE {
    tagEDGE *nextSucc;    // 0
    tagEDGE *nextPred;    // 4
    tagBLOCK *src;        // 8
    tagBLOCK *dst;        // 0xc
};
struct tagBLOCK {
    tagBLOCK *next;        // 0
    char field_4[4];
    tagEDGE *preds;        // 8
    tagEDGE *succs;        // 0xc
    char field_10[8];
    unsigned char flags;   // 0x18
    char field_19[3];
    Tuple *first;          // 0x1c
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;    // 8
    char field_9[3];
    tagSYM *base;          // 0xc
    char field_10b[8];
    Tuple *field_18;       // 0x18
    tagSYM *equivNext;     // 0x10
    char field_14[0xc];
    int key;               // 0x20
    long size;             // 0x24
    long offset;           // 0x28
};

extern unsigned char TupCCReverse[];
extern unsigned char TupCCInverse[];

Tuple *FindUse(Tuple *, Tuple **);
int SbvTestBit(tagBV *, unsigned);
void SbvSetBit(tagBV *, unsigned);
void FgTakenNotTaken(tagBLOCK *, tagEDGE *, tagEDGE **, tagEDGE **);
Tuple *PtInlAssertExpr(Tuple *lhs, Tuple *rhs, unsigned char cc, tagBLOCK *blk);
void InsertAfter(Tuple *, Tuple *);

void __fastcall PtInlPropAssertion(Tuple *cmp, tagBV *set, tagBLOCK *blk, tagBLOCK *pred)
{
    Tuple *dummy;
    Tuple *br = FindUse(cmp, &dummy);
    if (br->kind != 0x11)
        return;
    if (br->field_3c == 0) {
        unsigned op = br->opcode;
        if (op != 0x54d && (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f ||
                           op == 0x6ae || op == 0x6af))
            return;
    }
    if (!blk->succs || !blk->succs->nextSucc)
        return;
    Tuple *a = (Tuple *)cmp->field_28;
    Tuple *other = a->next;
    unsigned char cc = (unsigned char)br->condition & 0x1f;
    Tuple *lhs;
    if (a->kind == 2 && ((tagSYM *)a->field_24)->field_18 == 0 && ((1 << other->kind) & 0x398)) {
        lhs = a;
    } else {
        if (!((1 << a->kind) & 0x398) || other->kind != 2)
            return;
        lhs = other;
        other = a;
        cc = TupCCReverse[cc];
    }
    tagSYM *s = (tagSYM *)lhs->field_24;
    if (SbvTestBit(set, s->key))
        return;
    if (s->kind == 5 || s->kind == 4 || s->kind == 3 || s->kind == 6 || !SbvTestBit(set, -2)) {
        for (tagSYM *m = s->base; m; m = m->equivNext)
            if (m == s || (s->offset < m->offset + m->size && m->offset < s->offset + s->size))
                SbvSetBit(set, m->key);
        tagEDGE *e1 = blk->succs;
        tagEDGE *e2 = e1->nextSucc;
        if (e2->dst != blk->next) {
            tagEDGE *x = e1;
            e1 = e2;
            e2 = x;
        }
        tagBLOCK *tFalse = (tagBLOCK *)e1->dst;
        tagBLOCK *tTrue = (tagBLOCK *)e2->dst;
        if (!(tFalse->flags & 1) && (!tFalse->preds || !tFalse->preds->nextPred)) {
            Tuple *nt = PtInlAssertExpr(lhs, other, cc, blk);
            InsertAfter(*(Tuple **)((char *)tFalse->first + 4), nt);
        }
        if (!(tTrue->flags & 1) && (!tTrue->preds || !tTrue->preds->nextPred)) {
            Tuple *nt = PtInlAssertExpr(lhs, other, TupCCInverse[cc], blk);
            if (*(unsigned char *)((char *)tTrue->first + 4 + 0xc) == 0x1a)
                InsertAfter(*(Tuple **)((char *)tTrue->first + 4), nt);
            else
                InsertAfter(tTrue->first, nt);
        }
    }
}



