// Insert an airlock between an arc's source and destination.
#include "tuple.h"

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
    char field_24[0x98];
    unsigned char profiled;
    char field_bd;
    short field_be;
    short field_c0;
    char field_c2[14];
    __int64 count;
};

struct tagARC {
    char field_0[0x18];
    __int64 count;
    unsigned char field_20;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
    char field_c[0x3c];
    unsigned baseLine;
};

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;
};
#pragma pack(pop)

struct LineState {
    unsigned absolute;
    int field_4[2];
    unsigned line;
};

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) LineState tls_dcb0;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
Tuple *FgIsTransferTarget(Tuple *, Tuple *);
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
__int64 PogoFgAirlockCount(tagARC *, tagBLOCK *);

static __forceinline bool IsTransfer(Tuple *t)
{
    return (1u << (t->kind & 31)) & 0xa0000;
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool NeedsGoto(Tuple *t)
{
    while (t && !(t->flags & 1) && t->kind != KIND_LABEL)
        t = t->prev;
    if (!t || !IsTransfer(t))
        return true;
    if (t->kind != 0x11)
        return false;
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d || (op > 0x5bb && !IsExtendedBranch(op));
}

static __forceinline void SetLine(tagFUNC *f, Tuple *t)
{
    tls_dcb0.line = t->prev->line;
    if (t->prev->line)
        tls_dcb0.absolute = t->prev->line + f->baseLine;
}

// @ 0x100471f0 open 82% regalloc: the profile count uses different stack slots and transfer-mask tests use different registers
tagBLOCK *FgInsertAirlockBlock(tagFUNC *f, tagARC *arc, tagBLOCK *source, tagBLOCK *dest)
{
    // The profile query appears on both sides of the count snapshot.
    // Capture both counts before GrDeleteEdge can recycle the original arc.
    __int64 profileCount = tls_1073c == 2 ? PogoFgAirlockCount(arc, source) : arc->count;
    __int64 arcCount = arc->count;
    if (tls_1073c == 2)
        profileCount = PogoFgAirlockCount(arc, source);
    GrDeleteEdge(f->graph, (tagGRAPHEDGE *)arc);

    Tuple *marker = Tuple::MakeBlock();
    Tuple::InsertBefore(dest->marker, marker);
    tagBLOCK *inserted = FgInsertBlock(f, dest, marker, dest->marker);
    inserted->field_be = dest->field_be;
    inserted->field_c0 = dest->field_c0;
    if (tls_1073c == 2) {
        inserted->count = profileCount;
        inserted->profiled = 1;
    }

    tagARC *in = FgAddArc(f, source, inserted);
    in->count = arcCount;
    in->field_20 = 1;
    tagARC *out = FgAddArc(f, inserted, dest);
    out->count = arcCount;
    out->field_20 = 1;

    Tuple *label = dest->marker;
    while (label && label->kind != KIND_LABEL)
        label = label->next;

    Tuple *t = source->last;
    while (t && !IsTransfer(t))
        t = t->prev;
    // Walk back past intervening markers while successive transfers miss.
    Tuple *branch = 0;
    while (t && IsTransfer(t)) {
        branch = FgIsTransferTarget(t, label);
        if (branch)
            break;
        do {
            t = t->prev;
        } while (t->kind == 0x1b);
    }
    if (branch) {
        Tuple *newLabel = FgMakeLabelInBlock(newlabel(), inserted);
        Tuple::ReplaceBranchTarget(branch, newLabel, 1);
        LabelInfo *info = (LabelInfo *)label->field_2c;
        if (info->flags & 4) {
            info->flags &= ~4;
            ((LabelInfo *)newLabel->field_2c)->flags |= 4;
        }
        SetLine(f, inserted->last);
        FgMakeGoto(label, inserted->last);
    }
    if (inserted->marker != source->last && NeedsGoto(inserted->marker)) {
        SetLine(f, inserted->marker);
        FgMakeGoto(label, inserted->marker);
    }
    return inserted;
}
