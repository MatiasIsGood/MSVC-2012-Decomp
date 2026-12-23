// PpCanPropagateForward (ssapeepscommon.obj): may a leaf defined by def be used at use instead of at def.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 0x08
};
struct tagBV {
    unsigned __int64 *bits;
};
struct tagEDGE {
    tagEDGE *nextOutgoing, *nextIncoming; // 0x00, 0x04
    tagBLOCK *source, *sink;              // 0x08, 0x0c
};
struct tagBLOCK {
    tagBLOCK *next, *prev;                // 0x00, 0x04
    tagEDGE *incoming;                   // 0x08
    char field_c[0xc];
    unsigned flags;                      // 0x18
    Tuple *first, *end;                   // 0x1c, 0x20
    char field_24[0x78];
    tagBV *dom;                          // 0x9c
    char field_a0[0x18];
    int number;                          // 0xb8
};

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern unsigned __int64 BIT_masks[];
extern unsigned __int64 g_100013b4[];
extern __declspec(thread) char tls_0[];

int __fastcall PpSsaDefInRange(Tuple *first, Tuple *last, Tuple *leaf);
int __fastcall PpCanPropagateForwardStep(Tuple *leaf, tagBLOCK *block);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall EquivType(TupleType *a, TupleType *b);

// @ 0x100dcb00 open 53% other: ported from the 2005 source (ssapeepscommon.c:835); the 2012 version has a def-opcode jump-table switch and EquivType checks that are only approximated, the post-color reg/kind branch is approximate, and the 467-byte cold area is not reproduced
int __fastcall PpCanPropagateForward(Tuple *leaf, Tuple *def, Tuple *use)
{
    unsigned kb = (1 << leaf->kind) & 0x180;
    tagBLOCK *bd = (tagBLOCK *)def->block;
    tagBLOCK *bu = (tagBLOCK *)use->block;

    if (kb)
        return 1;
    if (use->opcode == 0x529 || use->opcode == 0x52a)
        return 0;
    int *postColor = (int *)(tls_0 + 0x11cc4);
    if (*postColor != 0 && leaf->kind == 1) {
        Tuple *lv;
        if (*(int *)((char *)leaf + 0x28) != 0 &&
            ((*(unsigned *)((char *)leaf + 0x14)) & 3) == 2 &&
            (lv = (Tuple *)*(int *)((char *)leaf + 0x18)) != 0 &&
            (*(unsigned *)((char *)lv + 0x14) & 3) == 2 &&
            ((Tuple *)*(int *)((char *)lv + 0x18)) != 0 &&
            bd == bu)
            return PpSsaDefInRange(def, use->prev, leaf) == 0;
        return 0;
    }
    if (((*(int *)((char *)leaf + 0x28) != 0 && (kb & 6) &&
          *(int *)(((tagSYM *)*(int *)((char *)leaf + 0x24))->kind + 0) != 0) ||
         (leaf->kind == 1 && (*(unsigned *)((char *)leaf + 0x1c) & 0x40))) &&
        *(int *)((char *)leaf + 0x28) == *(int *)(((tagSYM *)*(int *)((char *)leaf + 0x24)))->kind)
        return 1;
    Tuple *dst = def->dst;
    if (!(def->kind == 1 && dst != 0)) {
        if (*(int *)((char *)leaf + 0x18) != 0 && def == (Tuple *)*(int *)((char *)leaf + 0x18) && dst != 0) {
            for (Tuple *dd = dst; dd; dd = dd->next)
                for (Tuple *ss = def->src; ss; ss = ss->next)
                    if (ItfPartialInterf(dd, ss))
                        return 0;
        }
    }
    Tuple *from = def->next;
    if (def->src != 0) {
        TupleType *ty = (TupleType *)((char *)def->src + 0x10);
        if (EquivType(ty, &g_103e7370) || EquivType(ty, &g_103e736c))
            return 1;
    }
    if (bd == bu) {
        Tuple *to = use;
        if (from != use && use->opcode != 0x298)
            to = use->prev;
        return PpSsaDefInRange(from, to, leaf) == 0;
    }
    if (PpSsaDefInRange(from, bd->end, leaf) != 0)
        return 0;
    Tuple *to = use;
    if (use->opcode != 0x298) {
        int atUse = 0;
        if (*postColor == 0) {
            if (leaf->kind == 1 && ((tagSYM *)*(int *)((char *)leaf + 0x28))->kind == 1)
                atUse = 1;
            else if (leaf->kind == 6) {
                Tuple *mb = (Tuple *)*(int *)((char *)leaf + 0x28);
                Tuple *mi = (Tuple *)*(int *)((char *)leaf + 0x2c);
                if (mb != 0 && mb->kind == 1 && ((tagSYM *)mb->sym)->kind == 1)
                    atUse = 1;
                else if (mi != 0 && mi->kind == 1 && ((tagSYM *)mi->sym)->kind == 1)
                    atUse = 1;
            }
        }
        if (!atUse)
            to = use->prev;
    }
    if (PpSsaDefInRange(bu->first, to, leaf) != 0)
        return 0;
    for (tagBLOCK *g = bd->next; g; g = g->next)
        g->flags &= ~0x100000u;
    if (*postColor != 0) {
        for (tagBLOCK *g = bd->prev; g; g = g->prev) {
            unsigned n = (unsigned)bd->number;
            if (g->dom->bits[n >> 6] & BIT_masks[n & 63])
                g->flags &= ~0x100000u;
        }
    }
    bd->flags |= 0x100000u;
    for (tagEDGE *e = bu->incoming; e; e = e->nextIncoming) {
        tagBLOCK *pb = e->source;
        if (!(pb->flags & 0x100000u) && !PpCanPropagateForwardStep(leaf, pb))
            return 0;
    }
    return 1;
}


