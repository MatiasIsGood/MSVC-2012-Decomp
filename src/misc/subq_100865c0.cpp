// @ 0x100865c0 open 75% other: the TLS base load differs (fs:[0] vs fs:[0x2c]) and the second loop's bit test goes through tls_113f4[reg] with a +16 wrap this build doesn't reproduce; loop blocks also placed differently
// Move a save location to the common dominator of the current ones (see the 2005 reference
// misc.c), then pin the save on the first block that needs it. From misc.obj.
struct tagBV;
struct tagSHRINKLOC;
struct tagBLOCK;
struct Edge {
    char field_0[8];
    tagBLOCK *src;
};
struct tagBLOCK {
    char field_0[0x10];
    tagBLOCK *post_next;
    char field_14[0x10];
    unsigned long spIn;
    char field_28[0x74];
    tagBV *dominators;
    char field_a0[0x18];
    unsigned long number;
};
struct tagFLOWGRAPH {
    char field_0[8];
    tagBLOCK *post_first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
struct tagSHRINKLOC {
    tagSHRINKLOC *next;
    tagBLOCK *block;
    int field_8;
    Edge *edge;
};
struct tagSYM {
    char field_0[0x2c];
    int field_2c;
};
extern __declspec(thread) unsigned tls_dc50;
extern __declspec(thread) char *tls_113f4;
unsigned char FbvTestBit(tagBV *, unsigned long);
void FbvSetAll(tagBV *, unsigned long);
void FbvAnd(tagBV *, tagBV *);

int MscExpandSaveLoc(tagFUNC *func, tagBV *tmp, tagSHRINKLOC **saves, tagSHRINKLOC **restores, unsigned long reg)
{
    tagSHRINKLOC **slot = &saves[reg];
    tagSHRINKLOC *s = *slot;
    FbvSetAll(tmp, tls_dc50);
    for (tagSHRINKLOC *p = s; p; p = p->next) {
        tagBLOCK *blk = p->block;
        if (!blk)
            blk = p->edge->src;
        FbvAnd(tmp, blk->dominators);
    }
    for (tagBLOCK *b = func->graph->post_first; b; b = b->post_next)
        if (FbvTestBit(tmp, b->number)) {
            tagSYM *sym = (tagSYM *)(tls_113f4 + reg * 100);
            unsigned bit = 1u << (sym->field_2c + (reg > 16 ? 16 : 0));
            if (!(b->spIn & bit)) {
                b->spIn |= bit;
                (*slot)->block = b;
                return 1;
            }
        }
    return 1;
}
