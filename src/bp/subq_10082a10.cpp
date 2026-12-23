// Branch probabilities of a block's outgoing arcs: the ten Ball & Larus
// branch-prediction heuristics combined pairwise with Dempster-Shafer.

#include "tuple.h"

struct tagBLOCK;
struct tagARC;

struct tagARC {
    tagARC *nextOut;        // 0x00
    tagARC *nextIn;         // 0x04
    tagBLOCK *source;       // 0x08
    tagBLOCK *destination;  // 0x0c
    char field_10[8];
    __int64 count;          // 0x18
    char field_20[8];
    __int64 probability;    // 0x28
    __int64 backFrequency;  // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    char field_4[8];
    tagARC *succs;          // 0x0c
    char field_10[0x10];
    Tuple *last;            // 0x20
    char field_24[0x94];
    int number;             // 0xb8
    char field_bc[0x14];
    unsigned __int64 heuristicMask; // 0xd0
};

// The thread's state; PogoFlag lives at tls_1073c, 8 bytes into the block.
struct ThreadState {
    char field_0[0x10734];
    int pogoFlag;
};
extern __declspec(thread) char tls_0[];

// Tuple::kind values used here.
enum { KIND_BRANCH = 0x11, KIND_SWITCH = 0x13 };

struct BPheuristic {
    double probability;                                      // 0x00
    int (__fastcall *fn)(tagBLOCK *, tagBLOCK *, tagBLOCK *); // 0x08
    unsigned __int64 mask;                                   // 0x10
    const char *name;                                        // 0x18
};
extern BPheuristic g_100061b8[10];

int BpLoopBranchHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpRareCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpLoopHeaderHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpPointerHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpOpcodeHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpLoopExitHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpReturnHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpGuardHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
int BpStoreHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);
double DSCombine(double, double);
void BpAnnotateBranchTuple(Tuple *, tagBLOCK *);
void BpAnnotateSwitchTuple(Tuple *, tagBLOCK *);

#define ARC_PROB(a) (*(__int64 *)((char *)(a) + 0x28))

#define OPC(t) ((t)->opcode)
// A branch with a condition: a cc-setter list or one of the compare opcodes.
#define BP_IS_CONDBR(t) ((t)->kind == KIND_BRANCH && ((t)->condSetterList != 0 || OPC(t) == 0x54d || \
        (OPC(t) > 0x5bb && OPC(t) < 0x71d && OPC(t) != 0x627 && OPC(t) != 0x63f && OPC(t) != 0x6ae && OPC(t) != 0x6af)))

// @ 0x10082a10 open 89% layout: profile build moves rare blocks (nback++/arcA/mask+annotate tails); regalloc and the re-tested noPogo guard differ, p stays on x87 where the original spills it
void __fastcall BpBlockProbabilities(tagBLOCK *b)
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    int noPogo = state->pogoFlag == 0;
    int nsucc = 0;
    int nback = 0;
    Tuple *last = b->last->prev;
    tagARC *e;

    if (!b->succs)
        return;
    for (e = b->succs; e; e = e->nextOut) {
        if (e->source->number >= e->destination->number)
            nback++;
        nsucc++;
    }
    if (nsucc < 2) {
        if (nsucc == 1)
            ARC_PROB(b->succs) = 100000000;
        return;
    }

    unsigned __int64 mask;
    if (nback == 0 && nsucc <= 2) {
        tagBLOCK *s1 = b->next;
        tagBLOCK *s2 = 0;
        tagARC *arcA = 0;
        tagARC *arcB = b->succs;
        mask = 0;
        double p = 0.5;
        if (!BP_IS_CONDBR(last))
            s1 = b->succs->destination;
        for (e = b->succs; e; e = e->nextOut) {
            if (e->destination == s1)
                arcA = e;
            else {
                arcB = e;
                s2 = e->destination;
            }
        }
        if (s2) {
            unsigned i;
            int v;
            for (i = 0; i < 10; i++) {
                int r = g_100061b8[i].fn(b, s2, s1);
                if (r != -1) {
                    double q = (r == 1) ? g_100061b8[i].probability : 1.0 - g_100061b8[i].probability;
                    p = DSCombine(p, q);
                    mask |= g_100061b8[i].mask;
                }
            }
            v = (int)(p * 100000000.0);
            ARC_PROB(arcB) = v;
            ARC_PROB(arcA) = (__int64)100000000 - ARC_PROB(arcB);
            if (noPogo)
                b->heuristicMask = mask;
        } else {
            for (e = b->succs; e; e = e->nextOut)
                ARC_PROB(e) = 100000000 / nsucc;
            return;
        }
    } else if (nback != 0 && nback < nsucc) {
        for (e = b->succs; e; e = e->nextOut) {
            int v;
            if (e->source->number < e->destination->number)
                v = 12000000 / (nsucc - nback);
            else
                v = 88000000 / nback;
            ARC_PROB(e) = v;
        }
        if (noPogo)
            b->heuristicMask = 0x80;
    } else {
        for (e = b->succs; e; e = e->nextOut)
            ARC_PROB(e) = 100000000 / nsucc;
    }
    if (noPogo) {
        if (BP_IS_CONDBR(last))
            BpAnnotateBranchTuple(last, b);
        else if (last->kind == KIND_SWITCH)
            BpAnnotateSwitchTuple(last, b);
    }
}
