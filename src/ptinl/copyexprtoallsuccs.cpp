// Recursively copies an expression tuple into all marked successor blocks.
class Tuple;

struct tagBLOCK {
    char pad_00[0x0c];
    struct tagARCLIST *succs; // 0x0c
    char pad_10[0x08];
    unsigned int flags;       // 0x18
};

struct tagARCLIST {
    tagARCLIST *next;         // 0x00
    char pad_04[0x08];
    tagBLOCK *target;         // 0x0c
};

void __fastcall PtInlCopyExprOneBlock(Tuple *t, tagBLOCK *b);

// @ 0x1017deb0 forced 0,2,3,6,7,8,1,9,4,5; frame align on
void __fastcall PtInlCopyExprToAllSuccs(Tuple *t, tagBLOCK *b, tagBLOCK *stop)
{
    for (tagARCLIST *arc = b->succs; arc; arc = arc->next) {
        tagBLOCK *succ = arc->target;
        unsigned int flags = succ->flags;
        if ((flags & 2) || ((flags & 1) && b == stop))
            PtInlCopyExprOneBlock(t, succ);
        else if (flags & 1)
            PtInlCopyExprToAllSuccs(t, succ, stop);
    }
}
