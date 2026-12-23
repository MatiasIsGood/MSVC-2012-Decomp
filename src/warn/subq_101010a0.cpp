// @ 0x101010a0 open 78% regalloc: the original is profile-compiled, so its block order and register picks differ (it keeps b in esi, never in edi and second in ebx; this build swaps b and never and keeps second in memory), which also flips the class==1 materialization (sete vs sbb) and the frame reservation (sub esp, 8 vs push ecx); c2scope says "not a layout function" and speed:on is worse (449 bytes)
// WrnVirtualConstantFoldCompareMarkArcs from warn.obj (also in the 2005 compiler, warn.c): mark the
// arcs a virtual constant fold can prove untaken, then mark the arcs the flow keeps.
#include "tuple.h"

struct tagARC {
    tagARC *nextOut, *nextIn;
    tagBLOCK *source, *destination;
    unsigned flags;                 // 0x10
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *marker, *last;
    char field_24[0x94];
    int number;                     // 0xb8
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // 0x18
};

#pragma pack(push, 1)
struct BranchInfo { char field_0[0x37]; Tuple *target; };
#pragma pack(pop)

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// The original reads the same field again for every test instead of once.
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }

void __fastcall WrnVirtualConstantFoldCompareMarkArcs(tagFUNC *func, int second)
{
    tagARC *never;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        never = 0;
        Tuple *t;
        for (t = b->last->prev; t; t = t->prev) {
            if (!(t->flags & 1)) {
                if (t->kind == 0x19)
                    break;
                continue;
            }
            if (t->kind == 0x11 &&
                (t->condSetterList != 0 || t->opcode == 0x54d ||
                 (t->opcode > 0x5bb && !IsBranchOpcode(t->opcode))) &&
                !(t->flags & 8)) {
                Tuple *srcs = t->src;
                Tuple *cmp = SymOf(NextOf(srcs))->definition;
                if (cmp->opcode == 0x53d && SrcOf(cmp)->kind == 7 && NextOf(SrcOf(cmp))->kind == 7) {
                    Tuple *l0 = SrcOf(cmp);
                    Tuple *l1 = NextOf(l0);
                    int res = GoptIntCmpEval(*(__int64 *)&l0->field_28,
                                            *(__int64 *)&l1->field_28,
                                            (cmp->type.bits & 0x1f000) == 0x1000,
                                            cmp->type.bits & 0xfff,
                                            t->condition & 0x1f);
                    tagBLOCK *to;
                    if (res == 0)
                        to = (tagBLOCK *)((BranchInfo *)srcs->sym)->target->field_28;
                    else
                        to = b->next;
                    never = (tagARC *)GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)to);
                }
            }
            break;
        }
        unsigned bflags = b->flags;
        for (tagARC *e = b->outgoing; e; e = e->nextOut) {
            tagARC *a = e;
            int back = a->destination->number <= b->number;
            if (!(bflags & 1) || a == never || (second == 0 && back))
                a->flags &= ~1u;
            else
                a->flags |= 1;
            if (back && (bflags & 1))
                a->flags |= 0x200;
            else
                a->flags &= ~0x200u;
        }
    }
}
