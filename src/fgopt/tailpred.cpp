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

// The accumulator stays 32 bits wide until the final mask.
// @ 0x10189260 forced frame align on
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
