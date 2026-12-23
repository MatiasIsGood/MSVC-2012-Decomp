// @ 0x100b4540 open 92% regalloc: body follows the 2005 reference and the 2012 call list; prologue/local placement of merged and the ready-list register assignment differ (717 vs 762 bytes)
// FgTryHeadMerge: tries to merge the heads of two DAGs (the one after a jcc and the one after
// its label), moving matching instructions together.
#include "tuple.h"

struct tagDAGNODE;
struct tagFGDAGGRAPH;

struct tagDAGNODE {
    char field_0[0x10];
    tagDAGNODE *next;      // 0x10
    char field_14[8];
    Tuple *tup;           // 0x1c
};
struct tagFGDAGGRAPH {
    tagDAGNODE *first;    // 0
    char field_4[4];
    tagDAGNODE *ready;    // 8
    char field_c[4];
    char field_10[0x28];
    Tuple *anchor;        // 0x38
    unsigned char moved;  // 0x3c
};
struct tagSYM {
    char field_0[0x24];
    void *field_24;    // 0x24
};
struct ThreadState {
    char field_0[0x1073c];
    int pogoFlag;         // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    void *registers;      // 0x113f4
};

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

Tuple *FgDagFindEndTuple(Tuple *, Tuple *);
int FgOnePathToLabel(Tuple *);
void FgDagInitializeGraphHelper(tagFGDAGGRAPH *, int);
void DagBuildGraph(tagFGDAGGRAPH *, Tuple *, Tuple *);
void FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *);
void FgDagUseHeadNode(tagFGDAGGRAPH *, tagDAGNODE *);
int FgTupInterferesWithJcc(Tuple *, Tuple *);
int FgTupInterferesWithCCSetter(Tuple *, Tuple *, Tuple *);
Tuple *FindSrcRegInterf(Tuple *, void *);
int FgMdInstrsMatch(Tuple *, Tuple *);
void FgDagRemoveFromReadyList(tagFGDAGGRAPH *, tagDAGNODE *);
int FgDagMoveUserLabels(Tuple *, Tuple *, int);
void FgDoHeadMerge(tagFGDAGGRAPH *, tagFGDAGGRAPH *, Tuple *, Tuple *, Tuple *);
void MoveAfter(Tuple *, Tuple *);

int __fastcall FgTryHeadMerge(Tuple *jcc, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[_tls_index];
    int merged = 0;
    if (tls->pogoFlag == 1)
        return 0;
    Tuple *label = (Tuple *)jcc->src->sym->field_24;
    if (!FgOnePathToLabel(label))
        return 0;
    Tuple *endA = FgDagFindEndTuple(jcc, 0);
    if (endA == jcc)
        return 0;
    Tuple *endB = FgDagFindEndTuple(label, jcc);
    if (endB == label)
        return 0;
    FgDagInitializeGraphHelper(ga, *init);
    DagBuildGraph(ga, jcc->next, endA);
    FgDagRemoveUserLabelNodes(ga);
    FgDagUseHeadNode(ga, ga->first);
    FgDagInitializeGraphHelper(gb, *init);
    DagBuildGraph(gb, label->next, endB);
    FgDagRemoveUserLabelNodes(gb);
    FgDagUseHeadNode(gb, gb->first);
    *init = 0;
    Tuple *insertAt = jcc->prev;
    int beforeCmp = (insertAt->flags & TUPLE_IS_INSTR) && FgTupInterferesWithJcc(insertAt, jcc) &&
                    !FindSrcRegInterf(insertAt, (char *)tls->registers + 0x89e4);
    if (!beforeCmp)
        insertAt = jcc;
    for (;;) {
        int progress = 0;
        int blocked = 0;
        tagDAGNODE *na;
        for (na = ga->ready; na && !progress && !blocked; na = na->next) {
            for (tagDAGNODE *nb = gb->ready; nb; nb = nb->next) {
                Tuple *ta = na->tup;
                Tuple *tb = nb->tup;
                if (!FgMdInstrsMatch(ta, tb))
                    continue;
                if (beforeCmp) {
                    if (FgTupInterferesWithCCSetter(ta, insertAt, jcc)) {
                        blocked = 1;
                        break;
                    }
                } else if (FgTupInterferesWithJcc(ta, jcc)) {
                    FgDagRemoveFromReadyList(ga, na);
                    FgDagRemoveFromReadyList(gb, nb);
                    break;
                }
                Tuple *at = ga->anchor ? ga->anchor : jcc;
                Tuple *oldprev = ta->prev;
                MoveAfter(at, ta);
                ga->anchor = na->tup;
                FgDagMoveUserLabels(oldprev, na->tup, 0);
                FgDagRemoveFromReadyList(ga, na);
                FgDagUseHeadNode(ga, na);
                at = gb->anchor ? gb->anchor : label;
                oldprev = tb->prev;
                MoveAfter(at, tb);
                gb->anchor = nb->tup;
                gb->moved |= FgDagMoveUserLabels(oldprev, nb->tup, 0) & 1;
                FgDagRemoveFromReadyList(gb, nb);
                FgDagUseHeadNode(gb, nb);
                progress = 1;
                break;
            }
        }
        if (beforeCmp) {
            if (!progress) {
                if (!blocked)
                    break;
                if (ga->anchor != 0 && gb->anchor != 0) {
                    FgDoHeadMerge(ga, gb, insertAt, jcc, label);
                    gb->anchor = 0;
                    ga->anchor = 0;
                    merged = 1;
                }
            }
            beforeCmp = 0;
            insertAt = jcc;
            continue;
        }
        if (!progress)
            break;
    }
    if (ga->anchor != 0 && gb->anchor != 0) {
        FgDoHeadMerge(ga, gb, insertAt, jcc, label);
        merged = 1;
    }
    return merged;
}


