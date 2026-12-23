// build: ltcg
// Attempts to convert a conditional branch into a question (select) tuple (misc.obj).
#include "tuple.h"

struct tagSEHINFO;
struct QuestionInfo {
    Tuple *field_0;            // 0x00
    Tuple *field_4;            // 0x04
    Tuple *field_8;            // 0x08
    Tuple *field_c;            // 0x0c
    Tuple *field_10;           // 0x10
    Tuple *field_14;           // 0x14
    Tuple *field_18;           // 0x18
    Tuple *field_1c;           // 0x1c
    Tuple *field_20;           // 0x20
    Tuple *field_24;           // 0x24
    int field_28;              // 0x28
};

extern unsigned char TupCCInverse[];
int __fastcall Tuple_HasBranchLabel(Tuple *);
bool __fastcall MscQuestionSkipDuringWalk(Tuple *);
bool __fastcall MscAvoidGlobalRefetchingSym(Tuple *);
bool __fastcall MscUnsafeQuestionArmLeaf(Tuple *);
bool __fastcall MscQuestionMatchLhs(Tuple *, Tuple *);

static bool IsExtendedBranch(unsigned op)
{
    if (op >= 0x71d)
        return true;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return true;
    return false;
}

// @ 0x1004e420 open 28% other: 2012-only question-building analysis; only the first half of the branch/label walk reconstructed, info fields mapped by offset
bool __fastcall MscQuestionCanBuild(Tuple *t, QuestionInfo &info)
{
    Tuple *branch = t;
    Tuple *p;
    unsigned char cc;

    info.field_28 = 0;
    info.field_24 = 0;
    if (!Tuple_HasBranchLabel(t))
        return false;
    if (t->flags & 8)
        return false;
    Tuple *src = t->src;
    Tuple *target = *(Tuple **)((char *)((Tuple *)src->sym) + 0x37);
    cc = TupCCInverse[t->condition & 0x1f];
    if ((Tuple *)((Tuple *)src->next->sym)->prev != t->prev)
        return false;
    p = (Tuple *)target->prev;
    while (MscQuestionSkipDuringWalk(p))
        p = p->prev;
    if (p->kind != 0x11 || p->field_3c != 0 || p->opcode == 0x54d)
        return false;
    if (p->opcode > 0x5bb && !IsExtendedBranch(p->opcode))
        return false;

    Tuple *q = (Tuple *)target->src;
    if (q != 0) {
        while (q != 0 && *(Tuple **)((char *)q + 0x10) != branch)
            q = q->next;
    }
    if (p->opcode != 0x510) {
        info.field_14 = p;
        return false;
    }

    // OPASSIGN arm
    Tuple *lhs = (Tuple *)((Tuple *)p->src)->sym;
    Tuple *lhsTarget = (Tuple *)*(Tuple **)((char *)lhs + 0x37);
    Tuple *walk = p->prev;
    info.field_10 = lhsTarget;
    if (MscQuestionSkipDuringWalk(walk)) {
        // 0x1004e64d: walk until the branch again
        return false;
    }
    if ((int)(p->opcode - 0x510) == 0)
        ;
    info.field_14 = walk;

    // match the right-hand side
    Tuple *cur = walk;
    for (;;) {
        if (MscQuestionSkipDuringWalk(cur))
            continue;
        if (cur == branch)
            break;
        return false;
    }
    return false;
}
