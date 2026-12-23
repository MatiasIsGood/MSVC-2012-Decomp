// PpSsaStCollectCandidates (ssapeepscommon.obj): walk each block forward collecting stores that might be
// dead; a later read drops a candidate, a full overwrite kills it. Returns the survivors.
#include "ssa.h"

struct TupleType { unsigned value; };

struct tagFUNC { char field_0[8]; void *fg; };

struct GRNODE {
    GRNODE *next;               // 0x00
    GRNODE *prev;               // 0x04
};
struct BLOCK {
    GRNODE *next;               // 0x00
    GRNODE *prev;               // 0x04
    char pad_8[0x1c - 8];
    Tuple *first;               // 0x1c
    Tuple *end;                 // 0x20
};
struct tagTUPLIST {
    tagTUPLIST *next;           // 0x00
    Tuple *t;                   // 0x04
};
struct GRAPH {
    GRNODE *first;              // 0x00
    GRNODE *last;               // 0x04
};
struct FG {
    GRAPH g;                    // 0x00
};

extern __declspec(thread) void *tls_11cc4;
extern __declspec(thread) void *tls_11cc8;   // the candidate-node free list
extern tagTUPLIST *PpSsaTlFree;
extern unsigned NextPasIndex;
extern int PpSsaPostColor;
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
extern char g_1007d2d8[];
extern void *g_1007d2c8[];

int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall ItfInterferenceOffset(Tuple *, Tuple *, int *);
int __fastcall PpSsaIndir1Covers2(Tuple *, Tuple *);
int __fastcall PpSsaIsTrackedIndir(Tuple *);
bool __fastcall IsDeadStoreableOperation(Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
void *__fastcall getmem(int pool, int size);

// @ 0x1007cf10 open 42% regalloc: main walk and candidate handling reconstructed from the 2005 source and the 2012 helper calls; the profile layout, the opcode dispatch and the register choices differ
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *f)
{
    GRNODE *gb;
    tagTUPLIST *head = 0;
    unsigned nextPas = NextPasIndex;

    for (gb = ((FG *)f->fg)->g.first; gb != 0; gb = gb->next) {
        BLOCK *b = (BLOCK *)gb;
        tagTUPLIST *mark = head;
        Tuple *t;

        for (t = b->first->next; t != b->end; t = t->next) {
            tagTUPLIST **cur;
            Tuple *d;

            if (!(t->flags & 1))
                continue;
            cur = &head;
            while (*cur != mark) {
                tagTUPLIST *c = *cur;
                Tuple *ci = c->t;
                Tuple *cd = ci->dst;
                Tuple *s;
                int gone = 0;

                for (s = t->src; s != 0; s = s->next) {
                    unsigned char k = s->kind;
                    if (k == 6 || k == 2 || k == 0xb) {
                        if (ItfPartialInterf(s, cd)) {
                            *cur = c->next;
                            c->next = PpSsaTlFree;
                            PpSsaTlFree = c;
                            gone = 1;
                            break;
                        }
                    }
                }
                if (!gone) {
                    if (PpSsaIndir1Covers2(cd, cd)) {
                        for (d = t->dst; d != 0; d = d->next) {
                            if (d->kind == 6 && PpSsaIndir1Covers2(d, cd)) {
                                PpSsaTupRemove(ci);
                                *cur = c->next;
                                c->next = PpSsaTlFree;
                                PpSsaTlFree = c;
                                nextPas = NextPasIndex;
                                gone = 1;
                                break;
                            }
                        }
                    }
                }
                if (gone)
                    continue;
                cur = &c->next;
            }
            if (t->flags & 1) {
                Tuple *d = t->dst;
                if (d->kind == 6 && PpSsaIsTrackedIndir(d)) {
                    unsigned pas = d->field_28;    // the PAS index of the memory operand
                    unsigned char se = QuerySideEffectHelper(d, 1);
                    if (se == 0 && pas != 3 && tls_11cc4 != 0) {
                        tagTUPLIST *n;
                        if (tls_11cc8 != 0) {
                            n = (tagTUPLIST *)tls_11cc8;
                            tls_11cc8 = n->next;
                        } else {
                            n = (tagTUPLIST *)getmem(8, 8);
                        }
                        t->field_24 = 1;
                        n->next = head;
                        n->t = t;
                        head = n;
                    }
                }
            }
        }
        tagTUPLIST **pp = &head;
        tagTUPLIST *p = head;
        while (p != mark) {
            if (p->t->field_24 == 0) {
                *pp = p->next;
                p->next = PpSsaTlFree;
                PpSsaTlFree = p;
            } else
                pp = &p->next;
            p = *pp;
        }
    }
    return head;
}
