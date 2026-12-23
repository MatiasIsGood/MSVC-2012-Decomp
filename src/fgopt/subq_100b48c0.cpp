// fgopt.obj: try inverting a loop's branch so that the fall-through becomes the loop body.
// The logic follows the 2005 reference (fgopt.c: FgTryLoopInversion); names and layouts are the
// 2012 ones read off this object's code.
#include "tuple.h"

struct tagSYMBOL;
struct tagDAGGRAPH;

struct tagFUNC {
    char pad_0[0x48];
    int baseLine;                                      // 0x48
};

struct tagDAGNODE {
    void *vtable;                                      // 0x00
    char pad_4[0xc];
    tagDAGNODE *next;                                  // 0x10
    char pad_14[8];
    Tuple *tup;                                        // 0x1c
};

struct tagFGDAGGRAPH {
    char pad_0[4];
    tagDAGNODE *last;                                  // 0x04
    tagDAGNODE *head;                                  // 0x08
    char pad_c[0x2c];
    Tuple *anchor;                                     // 0x38
    unsigned char moved;                               // 0x3c
};

struct tagTBRLIST {
    char pad_0[4];
    tagTBRLIST *next;                                  // 0x04
    char pad_8[8];
    Tuple *tup;                                        // 0x10
};

struct LabelSym {
    char pad_0[0x37];
    Tuple *label;                                      // 0x37, unaligned on purpose
};

extern __declspec(thread) int tls_1073c;                // PogoFlag
extern __declspec(thread) int tls_dd08;                 // Speed
extern __declspec(thread) int tls_dcbc;                 // LineOffset
extern __declspec(thread) int tls_dcb0;                 // LineNumber

Tuple *__fastcall FgIsInvBranch(Tuple *, Tuple *);
Tuple *__fastcall FgDagFindStartTuple(Tuple *, Tuple *);
void __fastcall FgDagInitializeGraphHelper(tagFGDAGGRAPH *, int);
void __fastcall DagBuildGraph(tagDAGGRAPH *, Tuple *, Tuple *);
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *);
void __fastcall FgDagUseTailNode(tagFGDAGGRAPH *, tagDAGNODE *);
void __fastcall FgDagUseHeadNode(tagFGDAGGRAPH *, tagDAGNODE *);
int __fastcall FgDagMoveUserLabels(Tuple *, Tuple *, Tuple **);
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *, tagDAGNODE *);
unsigned char __fastcall FgMdInstrsMatch(Tuple *, Tuple *);
void __fastcall PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void __fastcall PogoFgFixLoopInversion(Tuple *, Tuple *);
void __fastcall FgRelocateLabelsForMerge(Tuple *, Tuple *, Tuple *, unsigned long, int);
void __fastcall FgRemoveDeadRelocatedLabels();
void __fastcall RemoveRange(Tuple *, Tuple *);
void __fastcall FgMakeGoto(Tuple *, Tuple *);
void __fastcall MoveBefore(Tuple *, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall MakeLabel(tagSYMBOL *);

// The conditional-branch opcodes of this compiler; any other branch is a goto.
static __forceinline int IsCBranch(int op)
{
    return op == 0x54d ||
        (op > 0x5bb && op < 0x71d &&
         op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}

// @ 0x100b48c0 open 87% layout: the profile moved the whole body cold, so only the 66-byte early-exit piece is scored; its return block is laid out first here and the two PogoFlag/Speed branches invert
int __fastcall FgTryLoopInversion(tagFUNC *f, Tuple *jmp, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    Tuple *label;
    Tuple *a;
    Tuple *tgt = 0;
    Tuple *startA;
    Tuple *startB;
    tagTBRLIST *r;
    int matched = 0;
    int progress;

    if (tls_1073c == 1)
        return 0;
    if (tls_dd08 != 0)
        return 0;
    label = ((LabelSym *)jmp->src->sym)->label;
    a = FgIsInvBranch(label, jmp);
    if (a == 0) {
        // look through the other branches to the label for one that is an inverted-test jump
        for (r = (tagTBRLIST *)label->src; r != 0; r = r->next) {
            Tuple *br = r->tup;

            if (br->kind == 0x11 && br->field_3c == 0 && !IsCBranch(br->opcode) &&
                (a = FgIsInvBranch(br, jmp)) != 0) {
                tgt = br->next;
                break;
            }
        }
        if (r == 0)
            return 0;
    } else {
        tgt = 0;
    }
    if (tgt != 0) {
        Tuple *p;

        for (p = a->next; p != tgt; p = p->next)
            if (p->kind != 0x11)
                return 0;
    }
    startA = FgDagFindStartTuple(jmp, a);
    if (startA == a)
        return 0;
    startB = FgDagFindStartTuple(a, label);
    if (startB == label)
        return 0;
    FgDagInitializeGraphHelper(ga, *init);
    DagBuildGraph((tagDAGGRAPH *)ga, startA, jmp->prev);
    FgDagRemoveUserLabelNodes(ga);
    FgDagUseTailNode(ga, ga->last);
    FgDagInitializeGraphHelper(gb, *init);
    DagBuildGraph((tagDAGGRAPH *)gb, startB, a->prev);
    FgDagRemoveUserLabelNodes(gb);
    FgDagUseTailNode(gb, gb->last);
    *init = 0;
    do {
        tagDAGNODE *na;

        progress = 0;
        for (na = ga->head; na != 0; na = na->next) {
            Tuple *ta = na->tup;

            if (ta->kind == 0x1a) {
                ga->moved |= 1;
                ga->anchor = ta;
                progress = 1;
                FgDagMoveUserLabels(ta->prev, ta, &ga->anchor);
                FgDagRemoveFromReadyList(ga, na);
                FgDagUseTailNode(ga, na);
            } else {
                tagDAGNODE *nb;

                for (nb = gb->head; nb != 0; nb = nb->next) {
                    Tuple *tb = nb->tup;

                    if (tb->kind == 0x1a) {
                        gb->moved |= 1;
                        gb->anchor = tb;
                        progress = 1;
                        FgDagMoveUserLabels(tb->prev, tb, &gb->anchor);
                        FgDagRemoveFromReadyList(gb, nb);
                        FgDagUseTailNode(gb, nb);
                    } else if (FgMdInstrsMatch(ta, tb)) {
                        Tuple *oldprev = ta->prev;

                        if (!ga->anchor)
                            MoveBefore(jmp, ta);
                        ga->anchor = ta;
                        FgDagMoveUserLabels(oldprev, ta, 0);
                        FgDagRemoveFromReadyList(ga, na);
                        FgDagUseHeadNode(ga, na);
                        oldprev = tb->prev;
                        if (!gb->anchor)
                            MoveBefore(a, tb);
                        gb->anchor = tb;
                        gb->moved |= FgDagMoveUserLabels(oldprev, tb, 0) & 1;
                        FgDagRemoveFromReadyList(gb, nb);
                        FgDagUseHeadNode(gb, nb);
                        matched = 1;
                        progress = 1;
                        break;
                    }
                }
            }
        }
    } while (progress);
    if (matched) {
        Tuple *pa = ga->anchor->prev;
        Tuple *pb = gb->anchor->prev;
        Tuple *lab;

        if (tls_1073c == 2) {
            PogoFgFixMerge(pa->next, jmp, pb, a, 0);
            PogoFgFixLoopInversion(a, jmp);
        }
        if (ga->moved & 1) {
            FgRelocateLabelsForMerge(pa, pb, a, (unsigned long)-1, 1);
            FgRemoveDeadRelocatedLabels();
        }
        RemoveRange(pa->next, jmp->next);
        if (pb->line != 0) {
            tls_dcbc = pb->line;
            tls_dcb0 = f->baseLine + tls_dcbc;
        }
        lab = MakeLabel(newlabel());
        InsertAfter(pb, lab);
        lab->line = 0;
        if (pa->line != 0) {
            tls_dcbc = pa->line;
            tls_dcb0 = f->baseLine + tls_dcbc;
        }
        FgMakeGoto(lab, pa->next);
        return 1;
    }
    return 0;
}
