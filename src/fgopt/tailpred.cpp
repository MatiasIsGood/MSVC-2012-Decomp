// FgEliminateTailRecursionsInPredecessors (fgopt.obj).
struct tagFUNC;
struct tagBLOCK;
struct PredNode {
    char pad_0[4];
    PredNode *next;               // 4
    tagBLOCK *block;              // 8
};
struct tagBLOCK {
    char pad_0[8];
    PredNode *preds;              // 8
};

unsigned char __fastcall FgEliminateTailRecursionInBlock(tagFUNC *f, tagBLOCK *b);

// @ 0x10189260 open 79% frame: the original realigns the stack and accumulates in all of ebx
// A 32-bit accumulator makes the movzx/or ebx and the trailing and ebx,1 match. The only
// remaining difference is the double-aligned frame (push ebp / mov ebp,esp / and esp,-8),
// which no source under /Oy- produces; frame:align=on makes the build byte-exact.
unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b)
{
    unsigned found = 0;
    PredNode *p = b->preds;
    while (p) {
        PredNode *next = p->next;
        found |= FgEliminateTailRecursionInBlock(f, p->block);
        p = next;
    }
    return found & 1;
}
