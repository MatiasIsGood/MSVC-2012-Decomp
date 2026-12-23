// FgTryCommonHeadMerge: head-merge candidates (fgopt.obj) - the code before the label ends in a goto/return,
// so try each pair of plain gotos that target the label.
#include "decls.h"

// @ 0x100b2a00 open 85% regalloc: the original spills f to [ebp-4] (push ecx frame) and rotates the p/ref loops its own way; ours keeps f in ebx, has no frame, and duplicates the IS_GOTO walks

enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
};

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;         // 0x04
    char pad_8[0x8];
    Tuple *branch;           // 0x10
    int field_14;
    unsigned mark;           // 0x18
};

// A conditional jump: a branch with condition setters, the generic conditional branch, or one of the machine's
// conditional jumps (the jmp forms inside that opcode range excluded).
#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&          \
                       (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))
#define REFS(label) ((BranchRef *)(label)->src)

// The thread's compiler state; +0x10734 in its data is the profile mode (1: the profile is being collected).
// The data starts 8 bytes into the block, as the original's `add eax, 8` shows.
struct ThreadState {
    char header[8];
    char data[0x13000];
};
extern __declspec(thread) ThreadState tls_state;

int __fastcall FgDoCommonHeadMerge(tagFUNC *f, Tuple *a, Tuple *b);

int __fastcall FgTryCommonHeadMerge(tagFUNC *f, Tuple *label)
{
    Tuple *p;
    BranchRef *r;

    char *state = tls_state.data;
    __assume(state != 0);                 // keeps the original's `add eax, 8`
    if (*(int *)&state[0x10734] == 1)
        return 0;
    for (p = label->prev; p != 0; p = p->prev) {
        if (!(p->flags & 1))
            continue;
        if (!(IS_GOTO(p) || p->kind == KIND_RETURN))
            return 0;
        for (r = REFS(label); r != 0; r = r->next) {
            BranchRef *r2;
            if (!IS_GOTO(r->branch))
                continue;
            for (r2 = r->next; r2 != 0; r2 = r2->next)
                if (IS_GOTO(r2->branch) && FgDoCommonHeadMerge(f, r->branch, r2->branch))
                    return 1;
        }
        return 0;
    }
    return 0;
}
