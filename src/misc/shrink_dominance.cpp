struct tagBV;
struct tagBLOCK;
struct tagARC {
    tagARC *next, *nextPred;
    tagBLOCK *source, *target;
};
struct tagBLOCK {
    char field_0[8];
    tagARC *preds;
    char field_c[0x90];
    tagBV *dominators;
    char field_a0[0x18];
    unsigned long number;
};
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    tagARC *arc;
};
unsigned char FbvTestBit(tagBV *, unsigned long);

// @ 0x10044e90 forced 0,2,10,11,1/3,4,5,6,7,8,9
int Dominates(tagSHRINKLOC *a, tagSHRINKLOC *b)
{
    tagBV *dom = b->block->dominators;
    if (!FbvTestBit(dom, a->block->number))
        return 0;
    tagARC *arc = a->arc;
    if (!arc || arc == b->arc)
        return 1;
    tagBLOCK *target = arc->target;
    unsigned long number = target->number;
    if (!FbvTestBit(dom, number))
        return 0;
    tagARC *p = target->preds;
    if (p) {
        tagBLOCK *source = arc->source;
        do {
            if (p->source != source && !FbvTestBit(p->source->dominators, number))
                return 0;
            p = p->nextPred;
        } while (p);
    }
    return 1;
}
