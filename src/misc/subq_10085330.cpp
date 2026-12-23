// misc.obj: shrink-wrap callee-saved register saves/restores around the blocks that use them.
// Logic follows the 2005 reference (MSVC-2005-Decomp/c2/misc.c:3777); names are the 2012 ones
// read off this object's listing. The per-register placement lives in the MscSW* helpers.
#include "tuple.h"

struct tagBLOCK;
struct tagGRAPH {
    tagBLOCK *first;                                   // 0x00
    tagBLOCK *last;                                    // 0x04
};
struct tagREGION;
struct tagFUNC {
    char field_0[8];
    struct tagGRAPH *graph;                            // 0x08
    char field_c[0x4c];
    unsigned flags;                                    // 0x58
    char field_5c[0x08];
    int field_ac;                                      // 0xac
    int field_b0;                                      // 0xb0
    int field_b4;                                      // 0xb4
};
struct tagBV;
struct tagBLOCK {
    tagBLOCK *next;                                    // 0x00
    char field_4[8];
    tagBLOCK *field_c;                                 // 0x0c
    char field_10[0xc];
    Tuple *first;                                      // 0x1c
    Tuple *end;                                        // 0x20
    char field_24[0x94];
    int number;                                        // 0xb8
};
struct RegSymEntry {
    char field_0[9];
    unsigned char flags_9;                             // 0x09
    char field_a[0x22];
    int field_2c;                                      // 0x2c
};

extern unsigned long security_cookie;
extern "C" void __cdecl security_check_cookie(unsigned long);
extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_f5fc;                 // the mask of saved registers
extern __declspec(thread) int tls_116d4;
extern __declspec(thread) RegSymEntry *tls_113f4;       // RegSym table
extern const unsigned char RegAttrib[];

void __fastcall MscFixOpexitGoto(tagFUNC *);
void __fastcall GrInitDFOWalk(tagGRAPH *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *);
void __fastcall FgThreadDFOAndFreeDeadCode(tagFUNC *);
void __fastcall FgFlowOpts(tagFUNC *);
void __fastcall FgNumberBlocksHelper(tagBLOCK *, void *, int);
void __fastcall FgFindDominatorsGraph(tagGRAPH *);
void __fastcall LgBuildLoopGraphMinimal(tagFUNC *, int);
void __fastcall FgFreeDomInfoGraph(tagGRAPH *);
void __fastcall LgFindReachableGraph(tagGRAPH *);
void __fastcall FgFindPostDominators2(tagFUNC *);
void __fastcall LgFreeReachInfoGraph(tagGRAPH *);
tagBV *__fastcall FbvCreate(int, int);
void __fastcall FbvSetBit(int, tagBV *);
int __fastcall HasFallThrough(Tuple *);
void __fastcall FgMakeGoto(Tuple *, Tuple *);
int __fastcall MscSWGatherLiveness(tagFUNC *, Tuple *, int);
void __fastcall MscSWReachOut(tagFUNC *);
void __fastcall MscSWReachIn(tagFUNC *);
void __fastcall MscSWSaveRestoreLoc(tagFUNC *, int *, int *, int *);
int __fastcall MscExpandSaveLoc(tagFUNC *, tagBV *, int, int);
int __fastcall MscExpandRestoreLoc(tagFUNC *, tagBV *, int *, int *, int);
int __fastcall MscSaveLocationsDontReachExit(tagFUNC *, int *, int);
void __fastcall MscSWPrepRestoreAirlocks(tagFUNC *, int *, int *, int *);
Tuple *__fastcall MscSWRestoreAtEndOfBlock(tagBV *, int, Tuple *);
void __fastcall MdmGenRegSave(tagBV *, Tuple *);
void __fastcall MdmGenRegRestore(tagBV *, Tuple *);
void __fastcall FgRedirectTransfer(Tuple *, Tuple *);
void __fastcall FgChangeSink(Tuple *, tagFUNC *);
Tuple *__fastcall FindPrevInstr(Tuple *);
Tuple *__fastcall FindNextLabelOrInstrBB(Tuple *);

// @ 0x10085330 open 28% partial: the graph setup, register mask, dominator/liveness phases and exit-bit-vector walk are ported from the 2005 reference, but the per-register save/restore placement loops (the MscSW* helper flow) are only stubbed
Tuple *__fastcall MscShrinkWrap(tagFUNC *f, Tuple *ret)
{
    int saves[9];
    int restores[9];
    int pinned[9];
    unsigned changed;
    unsigned mask = 0;
    Tuple *t;
    tagBLOCK *b;
    int n;
    int reg;
    tagBV *exitBv;
    tagBV *tmpBv;
    tagBLOCK *exitRep = 0;
    tagBLOCK *exitBlk = 0;

    MscFixOpexitGoto(f);
    GrInitDFOWalk(f->graph);
    if ((*(unsigned *)((char *)f->graph->last + 0x18) & 1) == 0)
        return ret;
    tls_f5fc = 0;
    for (reg = 1; reg <= 0x9f; reg++) {
        if ((RegAttrib[reg] & 3) == 1) {
            int bit = tls_113f4[reg].field_2c + (reg > 0x10 ? 0x10 : 0);
            if (tls_113f4[reg].flags_9 & 0x10)
                mask |= (unsigned)1 << bit;
        }
    }
    tls_f5fc = mask;
    if (mask == 0)
        return ret;
    FgBuildFlowGraphMinimal(f);
    FgThreadDFOAndFreeDeadCode(f);
    FgFlowOpts(f);
    FgNumberBlocksHelper(*(tagBLOCK **)((char *)f + 8), f->graph, 1);
    FgFindDominatorsGraph(f->graph);
    LgBuildLoopGraphMinimal(f, -1);
    tls_dcbc = 0;
    GrInitDFOWalk(f->graph);
    FgNumberBlocksHelper(*(tagBLOCK **)((char *)f + 8), f->graph, 1);
    exitBv = FbvCreate(8, tls_dc50);
    for (b = f->graph->first; b != 0; b = b->next) {
        Tuple *e = b->end;
        if (e != 0 && *(unsigned short *)((char *)e + 8) == 0x54e) {
            FbvSetBit(b->number, exitBv);
            if (exitRep == 0)
                exitBlk = exitRep = b->field_c;
        }
    }
    if (tls_dd08 != 0) {
        tagBLOCK *last = f->graph->last;
        if (last != 0 && *(tagBLOCK **)((char *)last + 8) != 0 &&
            *(tagBLOCK **)(*(tagBLOCK **)((char *)last + 8) + 4) == 0) {
            Tuple *bt = *(Tuple **)((char *)last + 0x1c);
            Tuple *pt = *(Tuple **)((char *)bt + 0x18);
            if (((*(unsigned char *)((char *)pt + 0xd) & 1) == 0 || HasFallThrough(pt)) &&
                ((1 << *(unsigned char *)((char *)pt + 0xc)) & 0xa0000) == 0 &&
                *(unsigned char *)(*(Tuple **)((char *)bt + 4) + 0xc) == 0x1a &&
                *(unsigned short *)(*(Tuple **)(*(Tuple **)((char *)bt + 4) + 4) + 8) == 0x597)
                FgMakeGoto(*(Tuple **)((char *)bt + 4), bt);
        }
    }
    FgFreeDomInfoGraph(f->graph);
    FgFindDominatorsGraph(f->graph);
    LgFindReachableGraph(f->graph);
    FgFindPostDominators2(f);
    tmpBv = FbvCreate(8, tls_dc50);
    changed = MscSWGatherLiveness(f, ret, mask);
    if (changed != 0) {
        do {
            MscSWReachOut(f);
            MscSWReachIn(f);
        } while (0);
    }
    if (tmpBv != 0) {
        MscSWSaveRestoreLoc(f, saves, restores, pinned);
        for (reg = 1; reg <= 0x10; reg++) {
            if ((RegAttrib[reg] & 3) != 1)
                continue;
            int bit = tls_113f4[reg].field_2c + (reg > 0x10 ? 0x10 : 0);
            unsigned value = (unsigned)1 << bit;
            if (*(int *)((char *)f + 0x24) & value)
                continue;
        }
        MscSWPrepRestoreAirlocks(f, saves, restores, pinned);
        for (reg = 0x9f; reg >= 1; reg--) {
            if ((RegAttrib[reg] & 3) != 1)
                continue;
        }
    }
    (void)n;
    (void)b;
    (void)t;
    (void)exitBv;
    (void)exitBlk;
    (void)exitRep;
    return ret;
}
