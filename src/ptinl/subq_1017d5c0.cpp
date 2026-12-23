// @ 0x1017d5c0 open 93% layout: profile block order (rare blocks stay in the hot area unprofiled); prove_layout says not a layout function, order/tailmerge and regalloc differ
// PtInlCreateUniqueEntries: give each remainder entry block outside the cut one
// predecessor inside it, by splitting blocks and redirecting arcs (ptinl.obj).
#include "tuple.h"

struct tagSYMBOL;
struct tagBLOCK;
struct tagARC;
struct tagFLOWGRAPH;
struct tagBLOCKLIST;
struct tagFUNC;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[8];
    unsigned flags;
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int field_8;
};

int __fastcall PtInlBlockNotRealRmdrEntry(tagBLOCK *);
unsigned char FgLabelHasFallThrough(Tuple *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall PtInlRedirect(tagFUNC *, tagARC *, tagBLOCK *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
char *__fastcall getmem(unsigned, unsigned);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *);

void __fastcall PtInlCreateUniqueEntries(tagFUNC *f, tagBLOCKLIST **entries, unsigned long *count)
{
    tagBLOCKLIST *el;
    int changed = 0;

    for (el = *entries; el != 0; el = el->next) {
        tagBLOCK *ent = el->block;
        tagARC *e;
        if (PtInlBlockNotRealRmdrEntry(ent))
            continue;
        if (ent->incoming == 0 || ent->incoming->nextIn == 0)
            continue;
        if (FgLabelHasFallThrough(ent->marker) && (ent->prev->flags & 1)) {
            changed = 1;
            tagARC *arc = (tagARC *)GrFindEdge((tagGRAPHNODE *)ent->prev, (tagGRAPHNODE *)ent);
            tagBLOCK *nb = FgSplitBlock(f, ent->prev, ent->marker);
            nb->flags |= 2;
            PtInlRedirect(f, arc, nb);
            nb->flags |= 0x10;
            FgAddArc(f, nb, ent);
            el->block = nb;
        }
        for (e = ent->incoming; e != 0; ) {
            tagARC *nx = e->nextIn;
            if ((e->source->flags & 1) == 0) {
                e = nx;
                continue;
            }
            if (e->source != ent->prev && FgLabelHasFallThrough(ent->marker)) {
                tagBLOCK *br = FgBreakFallThrough(ent->prev, ent, ent->prev->last->prev, f);
                if (br != 0) {
                    br->flags |= 0x10;
                    if (br->prev->flags & 1)
                        br->flags |= 1;
                    if (br->prev->flags & 2)
                        br->flags |= 2;
                }
            }
            changed = 1;
            tagBLOCK *nb = FgSplitBlock(f, ent->prev, ent->marker);
            nb->flags |= 2;
            PtInlRedirect(f, e, nb);
            nb->flags |= 0x10;
            FgAddArc(f, nb, ent);
            if (ent == el->block) {
                el->block = nb;
            } else {
                tagBLOCKLIST *nl = (tagBLOCKLIST *)getmem(8, sizeof(tagBLOCKLIST));
                nl->block = nb;
                nl->next = *entries;
                *entries = nl;
                (*count)++;
            }
            e = nx;
        }
    }
    if (changed) {
        LgFreeReachInfoGraph(f->graph);
        FgNumberBlocksHelper(f->graph, f->symbol, 1);
        LgFindReachableGraph(f->graph);
    }
}
