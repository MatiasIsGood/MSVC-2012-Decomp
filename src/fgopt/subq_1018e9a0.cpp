// fgopt: inlining and layout.
// @ 0x1018e9a0 open 96% regalloc: b is allocated edi where the original has ebx (so edi is saved first and the early exit cannot share the epilogue); the remaining blocks are also profile-ordered. Register forcing is not available for this build.

struct tagBLOCK;
struct tagFLOWGRAPH;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned bits;                  // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    void *field_24;                 // 0x24
    void *field_28;                 // 0x28
    void *field_2c;                 // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    static int __fastcall HasBranchLabel(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *nextAlt;              // 0x04
    Tuple *tuples;                  // 0x08
    Tuple *lastTuple;               // 0x0c
    char pad_10[0xc];                // 0x10
    Tuple *first;                   // 0x1c
    Tuple *branchTuple;             // 0x20
    char pad_24[0x94];               // 0x24
    int number;                     // 0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x0
    tagBLOCK *last;                 // 0x4
};

struct tagFUNC {
    void *sym;                      // 0x0
    void *field_4;                  // 0x4
    tagFLOWGRAPH *graph;            // 0x8
};

#pragma pack(push, 1)
struct BranchInfo { char pad[0x37]; Tuple *target; };
#pragma pack(pop)
struct BlockRef { char pad_0[0x28]; void *block; };
struct BlockNum { char pad_0[0xb8]; int number; };

void __fastcall FgInvertAndSwapBranches(Tuple *jcc, Tuple *go);

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// A branch that falls through: not a conditional branch and not the exit goto.
static __forceinline bool IsGoto(Tuple *t)
{
    return t->field_3c == 0 && t->opcode != 0x54d &&
           (t->opcode <= 0x5bb || IsExtendedBranch(t->opcode));
}

static __forceinline int BlockNumber(Tuple *t)
{
    return ((BlockNum *)((BlockRef *)((BranchInfo *)t->src->field_24)->target)->block)->number;
}

// Make the backward branch of a jcc/goto pair the conditional one.
void __fastcall FgSimpleBranchPredict(tagFUNC *f)
{
    tagBLOCK *b;
    Tuple *last;
    Tuple *jcc;
    Tuple *go;

    for (b = f->graph->first; b; b = b->next) {
        last = b->branchTuple->prev;
        if (!(last->kind == 0x11 && Tuple::HasBranchLabel(last) && !(last->flags & 8)))
            continue;
        if (IsGoto(last)) {
            jcc = last->prev;
            if (!(jcc->kind == 0x11 && !IsGoto(jcc) && !(jcc->flags & 8)))
                continue;
            go = last;
        } else {
            go = b->next->first->next;
            if (go->kind != 0x11)
                continue;
            jcc = last;
        }
        if (!(IsGoto(go) && Tuple::HasBranchLabel(go) && !(go->flags & 8)))
            continue;
        if (jcc->dst == 0) {
            int jnum = BlockNumber(jcc);
            int bnum = b->number;
            int gnum = BlockNumber(go);
            if (gnum <= bnum && (bnum < jnum || jnum < gnum))
                FgInvertAndSwapBranches(jcc, go);
        }
    }
}
