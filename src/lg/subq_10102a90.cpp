// @ 0x10102a90 open 71% regalloc: prologue saves esi/edi in the original order and keeps tail/head in different registers; the ARC compare path also differs
// Is the zero-trip test worth moving: the tail has real code, or the loop is just head+tail,
// or the blocks between are jumps (see the 2005 reference lg.c). From lg.obj.
struct tagFUNC;
struct tagBLOCK;
struct tagARC;
struct tagLOOP;

class Tuple {
public:
    char field_0[4];
    Tuple *next;                    // 04
    unsigned opcode;                // 08
    unsigned char kind;             // 0c
    unsigned char flags;            // 0d
    char field_e[0x18 - 0xe];
    Tuple *prev;                    // 18
    char field_1c[0x24 - 0x1c];
    void *sym;                      // 24
    void *block;                    // 28
    char field_2c[4];
    Tuple *src;                     // 30
    char field_34[0x3c - 0x34];
    int field_3c;                   // 3c
    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 00
    tagBLOCK *prev;                 // 04
    tagARC *preds;                  // 08
    tagARC *succs;                  // 0c
    char field_10[0x1c - 0x10];
    Tuple *first;                   // 1c
    Tuple *last;                    // 20
    char field_24[0xac - 0x24];
    tagLOOP *loop;                  // ac
};

struct tagARC {
    tagARC *nextSucc;               // 00
    tagARC *nextPred;               // 04
    tagBLOCK *src;                  // 08
    tagBLOCK *dst;                  // 0c
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // 08
    char field_c[0x14 - 0xc];
    tagBLOCK *head;                 // 14
    tagBLOCK *tail;                 // 18
    char field_1c[0x4c - 0x1c];
    unsigned flags;                 // 4c
};

struct tagFUNC {
    char field_0[0xc];
    tagLOOP *loops;                 // 0c
};

enum { TK_BLOCK = 0x19, TK_BRANCH = 0x11 };

void __fastcall FgJumpInvert(tagBLOCK *block, tagFUNC *func);
void __fastcall FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken);

static __forceinline int IsUncondBranch(Tuple *t)
{
    if (t->field_3c != 0 || t->opcode == 0x54d)
        return 0;
    unsigned op = t->opcode;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 1;
    return 0;
}

int __fastcall LgUsefulZtripTest(tagFUNC *f, tagLOOP *l, tagBLOCK *head, tagBLOCK *tail)
{
    if (Tuple::FindPrevInstrBB(tail->last->prev))
        return 1;
    tagBLOCK *cur = head->next;
    if (cur == tail) {
        tail->loop = l->parent;
        l->tail = head;
        FgJumpInvert(head, f);
        return 0;
    }
    while (cur->last->prev->kind == TK_BRANCH && IsUncondBranch(cur->last->prev) &&
           !Tuple::FindPrevInstrBB(cur->last)) {
        cur = cur->next;
        if (cur == tail)
            return 1;
    }
    Tuple *pl = tail->first->prev;
    if (pl->kind == TK_BRANCH) {
        tagARC *taken, *notTaken;
        FgTakenNotTaken(tail->prev, &taken, &notTaken);
        if (taken->dst->loop == tail->loop->parent)
            return 0;
    }
    return 1;
}
