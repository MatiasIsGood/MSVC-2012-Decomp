// EhFreeOPPUSHSTATE (ehexcept.obj), LgFixupTails (lg.obj) and PtInlCodeMotion (ptinl.obj).
// LTCG: the original leaves out arguments nobody reads at two call sites (the recursive
// LgFixupTails call and PtInlCodeMotionEnd).
// build: ltcg
#include "tuple.h"

struct _eh_info;

struct HandlerList {
    struct HandlerOwner *field_0;
};

struct HandlerOwner {
    char field_0[0x1c];
    Tuple *tuples;                      // 0x1c
};

struct SharedHandler {
    char field_0[8];
    HandlerList *field_8;
    char field_c[0x58];
    unsigned refs;                      // 0x64
};

struct _eh_node_info {
    int field_0;
    int kind;                           // 0x04
    char field_8[0x40];
    void *field_48;                     // 0x48
};

struct _eh_node {
    _eh_node_info *field_0;
    _eh_node *field_4;
};

struct OPPUSHSTATE {
    int field_0;
    _eh_info *info;                     // 0x04
};

struct _eh_info {
    _eh_info *hashNext, *next, *stackNext, *original;
    union {
        unsigned char byte_10;
        struct {
            unsigned kind : 8;
            unsigned hasFlag : 1;
            unsigned field_11 : 1;
            unsigned keepLabel : 1;
        };
    };
    int state, previousState;
    _eh_info *owner;
    int field_20;
    unsigned long flag;
    void *flagSymbol;
    int field_2c, field_30;
    SharedHandler *handler;             // 0x34
};

struct EhFunc {
    char field_0[0x30];
    _eh_node *field_30;
    char field_34[0xe4 - 0x34];
    unsigned field_e4;                  // 0xe4
};

extern __declspec(thread) int tls_12428;
extern __declspec(thread) EhFunc *tls_dccc;
extern __declspec(thread) _eh_info *tls_db3c;
extern __declspec(thread) int tls_dd1c;
extern __declspec(thread) int tls_dd20;

// @ 0x1007c690 open 87% regalloc: the original homes t in its stack slot and reuses ecx for info and the handler; ours keeps t in edi across the first loop and info in edx
void __fastcall EhFreeOPPUSHSTATE(Tuple *t)
{
    int keep = 1;
    if (tls_12428)
        return;
    OPPUSHSTATE *data = (OPPUSHSTATE *)t->field_3c;
    _eh_info *info = data->info;
    if (!info)
        return;
    if (!data->info->handler)
        return;
    data->info->handler->refs--;
    if (data->info->handler->refs == 0) {
        for (_eh_node **link = &tls_dccc->field_30; *link; link = &(*link)->field_4) {
            if ((*link)->field_0->kind == 7 &&
                (*link)->field_0->field_48 == data->info->handler) {
                *link = (*link)->field_4;
                break;
            }
        }
        Tuple::FreeList(data->info->handler->field_8->field_0->tuples);
    }
    for (_eh_info *p = tls_db3c; p; p = p->next) {
        if (p->kind == 7 || p->kind == 6 || p != ((OPPUSHSTATE *)t->field_3c)->info)
            keep &= p->keepLabel;
        else
            p->keepLabel = 1;
    }
    if (keep) {
        tls_dccc->field_e4 &= ~0x200000;
        if (!(tls_dccc->field_e4 & 0x800000)) {
            tls_dd1c = 0;
            tls_dd20 = 0;
        }
    }
}

struct tagARC;
struct tagFUNC;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagLOOP;

struct tagBLOCK {
    tagBLOCK *next;                     // 00
    tagBLOCK *prev;                     // 04
    tagARC *preds;                      // 08
    tagARC *succs;                      // 0c
    char field_10[8];
    unsigned field_18;                  // 18: flags
    Tuple *first;                       // 1c
    Tuple *last;                        // 20
    char field_24[0xac - 0x24];
    tagLOOP *loop;                      // ac
    char field_b0[8];
    int number;                         // b8
};

struct tagLOOP {
    tagLOOP *next;                      // 00
    tagLOOP *nested;                    // 04
    tagLOOP *parent;                    // 08
    char field_c[0x14 - 0xc];
    tagBLOCK *head;                     // 14
    tagBLOCK *tail;                     // 18
};

struct tagARC {
    tagARC *nextSucc;                   // 00
    tagARC *nextPred;                   // 04
    tagBLOCK *src;                      // 08
    tagBLOCK *dst;                      // 0c
};

extern __declspec(thread) int tls_ed04;

tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
int __fastcall LgTransferDest(tagARC *, Tuple *, Tuple *, tagFUNC *);
tagSYMBOL *__fastcall newlabel();
