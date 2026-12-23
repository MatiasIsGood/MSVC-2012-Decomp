// build: ltcg
// Flow-graph optimisation helpers.
#include "fgopt_internal.h"

// The flow-graph link stored in the type word at offset 0x10.
static inline Tuple *brLink(Tuple *t) { return *(Tuple **)((char *)t + 0x10); }

// @ 0x100484a0 open other: instruction sequence and register allocation differ
void __fastcall FgCoalesceLabelGroupBlks(Tuple *a, Tuple *b, Tuple *first, tagFUNC *f)
{
    (void)first;
    int moved = 0;
    Tuple *t = a;
    while (t != b) {
        Tuple *next = t->next;
        if (t->kind == 0x1a) {
            void **p = (void **)t->field_28;
            tagARC *arc = (tagARC *)*p;
            if (arc) {
                Tuple *n = *(Tuple **)((char *)arc + 4);
                LgTransferDest(arc, b, t, f);
                if (n) {
                    while (n) {
                        Tuple *nn = n->next;
                        Tuple::ReplaceBranchTarget(n, b, 0);
                        n = nn;
                    }
                } else if (t->src) {
                    Tuple *s = t->src;
                    while (s) {
                        Tuple *sn = s->next;
                        Tuple::ReplaceBranchTarget(s, b, 0);
                        s = sn;
                    }
                }
                Tuple *info = (Tuple *)t->field_2c;
                unsigned short fl = *(unsigned short *)((char *)info + 0x47);
                if (((fl >> 2) & 1) == 0) {
                    if (!moved) {
                        Tuple::MoveAfter(b, t);
                        moved = 1;
                    }
                    Tuple::RemoveLabel(t);
                } else {
                    Tuple *bi = (Tuple *)b->field_2c;
                    *(unsigned short *)((char *)bi + 0x47) |= 4;
                }
            }
        } else if (t->opcode == 0x59e) {
            FgCoalesceNBRefs(t, b);
        }
        t = next;
    }
}

int __fastcall FgTailMergeWithoutCheck(Tuple *a, Tuple *b);

// @ 0x10049530 open other: too few instructions; source structure and register allocation differ
Tuple *__fastcall FgCanMoveCode(Tuple *a, Tuple *b, tagFUNC *func)
{
    (void)func;
    Tuple *p = Tuple::FindPrevInstr(a);
    if (a->next && a->next->kind == 0x1a && a->next != b && p) {
        if (FgSafeLocation(p))
            return p;
        return 0;
    }
    if (tls_107fc != 0)
        return 0;
    Tuple *t = b;
    while (t) {
        if (t != a) {
            t = t->next;
            if (!t) return 0;
        }
        if ((t->flags & 1) && FgSafeLocation(t))
            return t;
        if (t->opcode == 0x59f)
            return t;
        if (FgStartsExceptBlock(t))
            return t;
        if (t->kind == 0x1a) {
            t = t->next;
            continue;
        }
        void *info = t->field_2c;
        unsigned char tag = *(unsigned char *)((char *)info + 0x35);
        if (tag == 0x56) {
            t = FgSkipExceptBlock(t);
            continue;
        }
        if (tag == 0x53)
            return t;
        t = t->next;
    }
    return 0;
}

// Linking the list transfer keeps both tuple argument registers live
// from TransferSrcs to TransferDsts.
__declspec(noinline) void Tuple::TransferSrcs(Tuple *to, Tuple *from)
{
    Tuple *last = 0;
    for (Tuple *t = to->src; t; t = t->next)
        last = t;
    if (last)
        last->next = from->src;
    else
        to->src = from->src;
    unsigned char flag = (unsigned char)from->field_38;
    from->src = 0;
    ((unsigned char *)&to->field_38)[0] |= flag & 1;
}

#pragma pack(push, 1)
struct BranchLabel {
    char field_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x100b4140 open 94% regalloc: with counts entry=1000 bi@1.0=0:0:0 bi@41.0=0:0:0 fill and speed off both loops have the original's shape; then 0 is in ebx from the start (the original: only after HasBranchLabel, pushed before its test) and the kind compared with 4 is not loaded into al
int __fastcall FgFixInvertedBranches(Tuple *t)
{
    Tuple *s = t->next;
    for (;;) {
        if (!s)
            return 0;
        if (s->kind == 0x11 && !s->field_3c) {
            unsigned op = s->opcode;
            if (op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op)) && !(s->flags & 8))
                break;
        }
        if ((s->flags & 1) || s->kind == 0x1a)
            return 0;
        s = s->next;
    }

    for (Tuple *c = s->next; c; c = c->next) {
        if (c->kind == 0x1a && c == ((BranchLabel *)t->src->field_24)->target && s->src->kind == 4) {
            Tuple::InvertCBranch(t);
            if (Tuple::HasBranchLabel(s)) {
                Tuple::ReplaceBranchTarget(t, ((BranchLabel *)s->src->field_24)->target, 0);
            } else {
                Tuple *label = Tuple::UnlinkSrc(s, s->src);
                Tuple::ReplaceBranchTarget(t, label, 0);
                Tuple::TransferSrcs(t, s);
                Tuple::TransferDsts(t, s);
                Tuple::AppendSrc(s, t->src);
            }
            if (!t->line)
                t->line = s->line;
            Tuple::RemoveBranch(s);
            return 1;
        }
        if ((c->flags & 1) || c->opcode == 0x59f)
            break;
    }
    return 0;
}

void __fastcall FgSimpleBranchPredict(tagFUNC *f);

int __fastcall FgTryCommonHeadMerge(tagFUNC *f, Tuple *t);

int __fastcall FgTryCommonTailMerge(tagFUNC *f, Tuple *t);

typedef Tuple *(__fastcall *FgCompareFn)(Tuple *);

// @ 0x100b4400 open other: too few instructions; source structure and register allocation differ
Tuple *__fastcall FgFindCompare(Tuple *t, FgCompareFn fn)
{
    Tuple *r = fn(t);
    if (!r || (r->flags & 1) == 0 || r->kind == 0xf)
        return 0;
    if (((1u << r->kind) & 0xa0000) == 0) {
        void *tls = *(void **)tls_index;
        int base = *(int *)((char *)tls + 8 + 0x113ec);
        char *tbl = (char *)base + 0x89e4;
        Tuple *d = (Tuple *)r->dst;
        if (d) {
            int kind = *(int *)(tbl + 0xc);
            if (d->kind == 1) {
                Tuple *c = (Tuple *)d->field_28;
                if (c && c->kind == kind) {
                    if (c != (Tuple *)tbl) {
                        int x = *(int *)((Tuple *)tbl + 0x24) + *(int *)((Tuple *)tbl + 0x28);
                        if (*(int *)((char *)c + 0x28) < x) {
                            int y = *(int *)((char *)c + 0x24) + *(int *)((char *)c + 0x28);
                            if (*(int *)((char *)tbl + 0x28) >= y)
                                return r;
                        }
                    }
                    return r;
                }
            } else if (d->kind == 0xa) {
                int bv = *(int *)((Tuple *)r + 0x20);
                if (SbvTestBit((tagBV *)bv, (unsigned)*(int *)((Tuple *)d->field_24 + 0x24)))
                    return r;
            }
        }
    }
    return r;
}
