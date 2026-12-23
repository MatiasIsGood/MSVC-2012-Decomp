// PtInlGetInlinee from ptinl.obj: cuts the entry part of a function into the inlinee
// (2005: c2/ptinl.c line 1106).
#include "pool.h"

struct tagFUNC;
struct tagENTRY;
struct tagCG;
struct tagCGShape;
struct tagFGRAPH;
struct tagGRNODE;
class Tuple;

struct tagCGShape { void *head; };                  // 0x00
struct tagCG { char field_0[0x40]; tagCGShape *shape; };  // 0x40
struct tagENTRY { char field_0[0x58]; tagCG *cg; };       // 0x58
struct tagFGRAPH {
    tagGRNODE *first;                              // 0x00
    tagGRNODE *last;
};
struct tagGRNODE {
    tagGRNODE *next;                               // 0x00
    char field_4[0x14];
    unsigned long flags;                           // 0x18
    char field_1c[0x8c];
    void *reach;                                   // 0xa8
    char field_ac[0xc];
    unsigned long number;                          // 0xb8
};
struct tagFUNC {
    tagENTRY *entry;                               // 0x00
    int field_4;                                   // 0x04
    tagFGRAPH *fg;                                 // 0x08
};

extern __declspec(thread) tagFUNC *tls_dccc;        // Function
extern __declspec(thread) int tls_1073c;            // PogoFlag

void __fastcall WpaGenConstParamInfoUse(tagFUNC *);
int __fastcall PtInlRemoveExitGotos(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *);
void __fastcall FgRemoveDuplicateArcs(tagFUNC *);
void __fastcall FgNumberBlocksHelper(tagFGRAPH *, void *, int);
void __fastcall LgFindReachableGraph(tagFGRAPH *);
void __fastcall GrInitUnvisited(tagFGRAPH *);
void __fastcall GrInitUnvisited2(tagFGRAPH *);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *, void **, unsigned long *);
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *, void **, unsigned long *);
int __fastcall FbvTestBit(void *v, unsigned long n);
void __fastcall PtInlDoInlineeClosure(tagFUNC *, void *);
void __fastcall PtInlDoRemainderClosure(tagFUNC *, void *);
void __fastcall PtInlFinishInlinee(tagFUNC *, void *, unsigned long, Tuple *);
void __fastcall LgFreeReachInfoGraph(tagFGRAPH *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall PtInlReplaceExitGotos(tagFUNC *);

// @ 0x1017e1c0 open 90%
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *f, Tuple *call)
{
    tagENTRY *entry = f->entry;
    void *list;
    unsigned long mask;
    tagFUNC *savedFunction;
    int hadGotos;
    tagGRNODE *g;

    if (entry->cg->shape->head != 0 || tls_1073c != 0) {
        list = 0;
        mask = 0;
        savedFunction = tls_dccc;
        tls_dccc = f;
        WpaGenConstParamInfoUse(f);
        hadGotos = PtInlRemoveExitGotos(f);
        FgBuildFlowGraphMinimal(f);
        FgRemoveDuplicateArcs(f);
        FgNumberBlocksHelper(f->fg, (void *)entry, 1);
        LgFindReachableGraph(f->fg);
        GrInitUnvisited(f->fg);
        GrInitUnvisited2(f->fg);
        if (tls_1073c == 2) {
            PogoInlineDecodeAllEntries(f, &list, &mask);
            for (g = f->fg->first; g != 0; g = g->next)
                if (FbvTestBit(g->reach, f->fg->first->number))
                    g->flags |= 1;
        } else {
            PtInlEncodeDecodeShape(f, &list, &mask);
            PtInlDoInlineeClosure(f, (void *)f->fg->first);
        }
        PtInlDoRemainderClosure(f, list);
        PtInlFinishInlinee(f, list, mask, call);
        LgFreeReachInfoGraph(f->fg);
        FgFreeExistingGraph(f);
        if (hadGotos)
            PtInlReplaceExitGotos(f);
        tls_dccc = savedFunction;
    }
    return f;
}
