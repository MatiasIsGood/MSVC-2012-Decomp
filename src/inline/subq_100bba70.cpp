// inline.obj: collect the inline candidate calls of a function.
// Logic follows the 2005 reference (MSVC-2005-Decomp/c2/inline.c:2289); names are the 2012
// ones read off this object's listing.
#include "tuple.h"

struct tagTUPLELIST;
struct tagSYMBOL;
struct tagSYM {
    TupleType type;                                    // 0x00
    tagSYMBOL *symbol;                                 // 0x04
    unsigned char kind;                                // 0x08
    unsigned char field_9, field_a, field_b;
    tagSYM *base;                                      // 0x0c
    tagSYM *nextEquiv;                                  // 0x10
    char field_14[4];
    Tuple *definition;                                 // 0x18
};
struct tagBLOCK { char pad_0[0x1c]; Tuple *first; };
struct tagCANDIDATES {
    tagCANDIDATES *next;                               // 0x00
    Tuple *call;                                       // 0x04
    int depth;                                         // 0x08
    int field_c;                                       // 0x0c
    unsigned wlo;                                      // 0x10
    unsigned whi;                                      // 0x14
    unsigned char f18;                                 // 0x18
    char pad_19[3];
    unsigned flags;                                    // 0x1c
};
struct SymLink {
    SymLink *next;                                     // 0x00
    tagSYM *key;                                       // 0x04
    unsigned char seen;                                // 0x08
};
struct tagBLOCKS { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;                                 // 0x08
    char field_c[0x3c];
    int baseLine;                                      // 0x48
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern unsigned InlFuncSize;

Tuple *__fastcall SduMoveExpr(Tuple *);
int __fastcall InlIsNormalCall(Tuple *);
int __fastcall InlCallTupleIsCandidate(Tuple *, tagFUNC *, int, int, int);
void __fastcall WarnForFailedInline(tagSYM *, Tuple *);
void __fastcall FlagAsmAliasedVars(Tuple *);
void __fastcall WrnUpdateMarklist(Tuple *, Tuple *, int);
void *__fastcall getmem(int, unsigned);

// @ 0x100bba70 open 41% regalloc: the 2012 signature adds the candidate head and a TUPLELIST out-param, and the non-real tuple cases (labels, blocks, asm) are only partly reproduced against the 2005 reference; profile block order and register allocation differ
tagCANDIDATES *__fastcall GetInlineCandidates(tagFUNC *f, int *count, int inlineFlag, int hasFg, tagTUPLELIST **out)
{
    tagCANDIDATES *head = 0, *tail = 0, *c;
    SymLink *recSeen = 0;
    Tuple *t, *nx;
    int pragDepth = 0, stack = 0, inTry = 0, inHandler = 0, inCatch = 0, nReal = 0, wantInLoop = 0;
    short loopCnt = 0;
    unsigned wlo = 0xffffffff, whi = 0xffffffff;

    (void)hasFg;
    *count = 0;
    for (t = f->blocks->first->first; ; t = nx) {
        if (t == 0) {
            if (InlFuncSize == (unsigned)-1)
                InlFuncSize = nReal;
            for (c = head; c != 0; c = c->next) {
                tagSYM *e = (tagSYM *)c->call->src->sym;
                if (*(unsigned *)((char *)e + 0x50) & 0x10) {
                    for (SymLink *s = recSeen; s != 0; s = s->next) {
                        if (s->key == e) {
                            c->f18 = s->seen;
                            break;
                        }
                    }
                }
            }
            return head;
        }
        if (t->line != 0) {
            tls_dcbc = t->line;
            tls_dcb0 = f->baseLine + t->line;
        }
        nx = t->next;
        if (!(t->flags & 1))
            continue;
        nReal++;
        {
            Tuple *l;
            int any = 0;
            for (l = t->src; l != 0; l = l->next)
                if ((l->kind == 1 || l->kind == 6) && l->sym->definition != 0)
                    stack--;
            for (l = *(Tuple **)((char *)t + 0x2c); l != 0; l = l->next)
                if ((l->kind == 1 || l->kind == 6) && l->sym->definition != 0) {
                    any = 1;
                    stack++;
                }
            *(unsigned short *)((char *)t + 0x1c) = (unsigned short)stack;
            if (!any) {
                if (nReal == 0 || stack <= 0) {
                    if (wantInLoop == 0 && stack > 0)
                        wantInLoop = 1;
                }
            }
            if (wantInLoop == 0) {
                if (stack > 0)
                    wantInLoop = 1;
            } else {
                Tuple *root = t;
                if (t->kind == 0x12) {
                    if (t->src && ((1u << (t->src->kind & 0x1f)) & 6) && t->src->sym->definition)
                        root = t->src->sym->definition;
                    else
                        root = 0;
                }
                if (root)
                    SduMoveExpr(root);
                if (stack == 0)
                    wantInLoop = 0;
            }
        }
        if (t->kind == 0x16) {
            int ok, bottomUpLeaf;
            tagSYM *e;
            if (t->line != 0) {
                tls_dcbc = t->line;
                tls_dcb0 = f->baseLine + t->line;
            }
            if (InlIsNormalCall(t) && !(*(unsigned char *)((char *)t + 0x30) & 1)) {
                Tuple *s = t->src;
                if (s->kind == 2)
                    e = s->sym;
                else
                    e = s->sym->base;
                ok = InlCallTupleIsCandidate(t, f, inlineFlag, pragDepth, 0);
                if (ok == 0 && *(int *)((char *)e + 0x50) & 0x400) {
                    bottomUpLeaf = 1;
                } else {
                    bottomUpLeaf = 0;
                    if (ok == 0) {
                        WarnForFailedInline(e, t);
                        continue;
                    }
                }
                c = (tagCANDIDATES *)getmem(0x18, 0x20);
                c->call = t;
                *(unsigned short *)((char *)t + 0x1c) = 0;
                c->depth = pragDepth;
                c->f18 = 1;
                c->flags = (c->flags & ~0x1fu) | (inHandler != 0) | (loopCnt != 0) << 2 |
                    (inCatch != 0) << 3 | bottomUpLeaf << 4;
                c->flags = (c->flags & ~2u) |
                    ((inTry == 0 || (*(unsigned char *)((char *)f + 0xac) & 8) && inlineFlag == 0 ||
                      *(unsigned *)((char *)e + 0x50) & 0x2000) ? 0 : 2);
                if ((wlo & whi) == 0xffffffff)
                    wlo = whi = 0;
                c->wlo = wlo;
                c->whi = whi;
                if (tail)
                    tail->next = c;
                else
                    head = c;
                tail = c;
                (*count)++;
                if (*(unsigned *)((char *)e + 0x50) & 0x10) {
                    SymLink *s2;
                    for (s2 = recSeen; s2 != 0; s2 = s2->next)
                        if (s2->key == e)
                            break;
                    if (s2 != 0) {
                        if (s2->seen != 0xff)
                            s2->seen++;
                    } else {
                        s2 = (SymLink *)getmem(0x18, 0xc);
                        s2->key = e;
                        s2->seen = 1;
                        s2->next = recSeen;
                        recSeen = s2;
                    }
                }
            }
        } else if (t->kind == 0x19 && t->opcode == 0x555) {
            FlagAsmAliasedVars(t->src);
        } else if (t->kind == 0x16) {
            switch (t->opcode) {
            case 0x2cf: case 0x2df:
                inTry++;
                break;
            case 0x2e0:
                if (*(int *)t->src != *(int *)(*(char **)t->src + 0x20))
                    break;
                // fall through
            case 0x2d1: case 0x2d5: case 0x2e8:
                inHandler++;
                inTry--;
                if (t->opcode == 0x2d1)
                    inCatch++;
                break;
            case 0x2d2: case 0x2d7: case 0x2e1:
                inHandler--;
                if (t->opcode == 0x2d2)
                    inCatch--;
                break;
            }
        }
    }
}
