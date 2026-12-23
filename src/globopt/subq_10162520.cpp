// Redirect the arc of a folded constant-compare jump to the label the branch really goes to.
#include "flowblocks.h"

extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_de78;

tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
Tuple *__fastcall FindPrevInstrBB(Tuple *t);
tagARC *__fastcall GrFindEdge(tagBLOCK *a, tagBLOCK *b);
void __fastcall GrDeleteEdge(tagBLOCK *g, tagARC *e);
tagARC *__fastcall FgAddArc(tagFUNC *f, tagBLOCK *a, tagBLOCK *b);
int __fastcall GoptListPush(int list, Tuple *t);
void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);

#pragma pack(push, 1)
struct BranchInfo {
    char field_0[0x37];
    Tuple *target;
};
#pragma pack(pop)

static __forceinline Tuple *TargetOf(Tuple *t)
{
    return ((BranchInfo *)t->src->field_24)->target;
}

// @ 0x10162520 open 25% partial: only the label-redirect entry and the arc rewiring are reproduced; the branch-scan loop, the switch handling and the PogoFgFixRedirectedCompare paths are missing, and the original is profile-split
tagARC *__fastcall GoptRedirectConstantCompareJump(tagFUNC *f, tagARC *arc, Tuple *br, int taken,
                                                   tagBLOCK *blk, Tuple *load)
{
    tagBLOCK *src = arc->source;
    tagBLOCK *old = arc->destination;
    Tuple *lab;
    int retarget = 1;
    tagARC *a;

    if (taken) {
        lab = TargetOf(br);
    } else {
        Tuple *nx = br->next;
        if (nx->kind == 0x11) {
            lab = TargetOf(nx);
        } else {
            lab = nx->next;
            if (lab->kind != KIND_LABEL) {
                if (br->line != 0) {
                    tls_dcbc = br->line;
                    tls_dcb0 = br->line + *(int *)((char *)f + 0x48);
                }
                lab = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(br->next, lab);
                lab->field_28 = *(int *)blk;
            }
        }
    }
    (void)load;

    Tuple *p = Tuple::FindPrevLabelOrInstrBB(src->last);
    blk = 0;
    (void)retarget;
    while (p) {
        p = Tuple::FindPrevInstrBB(p);
    }

    ReplaceBranchTarget(br, lab, 1);
    a = GrFindEdge(src, old);
    if (a) {
        GrDeleteEdge((tagBLOCK *)f->graph, a);
        a = FgAddArc(f, src, old);
        tls_de78 = GoptListPush(tls_de78, (Tuple *)a);
    }
    return a;
}
