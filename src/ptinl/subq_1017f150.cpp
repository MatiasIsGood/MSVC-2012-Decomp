// The BLOCK sets of the parameter dataflow: reduce the symbols live across the inline cut to a
// minimal set of parameters (ptinl.obj). Partial: the aggregate case is sketched.
struct tagFUNC;
struct tagBV;
struct tagSYM;

struct SbvIter { int field_0; int field_4; int field_8; };

struct tagBV {
    int field_0;
    unsigned char field_4;
};

struct tagGREDGE {
    int field_0;
    tagGREDGE *next;              // 0x04
    struct tagBLOCK *dst;         // 0x08
};
struct tagBLOCK {
    char field_0[0x18];
    unsigned flags;               // 0x18
    char field_1c[0x20];
    tagBV *field_3c;              // 0x3c
    tagBV *field_40;              // 0x40
    tagBV *field_44;              // 0x44
    tagBV *field_48;              // 0x48
    tagGREDGE *succs;             // hmm
};
struct tagBLOCKLIST {
    tagBLOCK *block;              // 0x00
    tagBLOCKLIST *next;           // 0x04
};
struct tagSYM {
    unsigned type;                // 0x00
    char field_4[8];
    tagSYM *base;                 // 0x0c
    tagSYM *equivNext;            // 0x10
    char field_14[0xc];
    unsigned key;                 // 0x20
    unsigned offset;              // 0x24
    unsigned size;                // 0x28
};

tagBV *BvAllocPbv(unsigned);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned SbvNextEx(tagBV *, SbvIter *);
void SbvClrBit(tagBV *, unsigned);
void SbvSetBit(tagBV *, unsigned);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
tagSYM *SymKeyToSym(unsigned);
int EquivType(tagSYM *, void *);

extern void *g_103ea4a4;
extern void *g_103ea4a8;
extern void *g_103ea4ac;

// @ 0x1017f150 open 72%
void __fastcall PtInlGetMinParamSets(tagFUNC *f, tagBLOCKLIST *list, tagBV *a, tagBV *b, tagBV *c)
{
    SbvIter it, it2;
    tagBV *tmp = BvAllocPbv(8);
    tmp->field_4 = 9;
    for (; list != 0; list = list->next) {
        SbvFreeList(tmp);
        for (tagGREDGE *e = list->block->succs; e != 0; e = e->next) {
            if (e->dst->flags & 1) {
                SbvCopy(tmp, e->dst->field_44);
                SbvAnd(tmp, list->block->field_40);
                SbvOr(c, tmp);
                SbvCopy(tmp, e->dst->field_3c);
                SbvAnd(tmp, list->block->field_48);
                SbvOr(b, tmp);
            }
        }
    }
    for (unsigned k = SbvNextEx(c, &it); k != (unsigned)-1; k = SbvNextEx(c, &it)) {
        for (tagSYM *m = SymKeyToSym(k); m != 0; m = m->equivNext)
            SbvClrBit(b, m->key);
    }
    SbvCopy(tmp, b);
    for (unsigned k = SbvNextEx(tmp, &it); k != (unsigned)-1; k = SbvNextEx(tmp, &it)) {
        tagSYM *s = SymKeyToSym(k);
        tagSYM *o = 0;
        for (unsigned k2 = SbvNextEx(a, &it2); k2 != (unsigned)-1; k2 = SbvNextEx(a, &it2)) {
            o = SymKeyToSym(k2);
            if (s->base == o->base && o->size <= s->size &&
                s->offset + s->size <= o->offset + o->size)
                break;                                  // s lies within o
            o = 0;
        }
        if (o != 0 && o != s) {
            SbvClrBit(b, s->key);
            SbvSetBit(b, o->key);
            s = o;
        }
        unsigned cls = (s->type >> 0xc) & 0x1f;
        if (cls == 6 || cls == 7) {                      // aggregates: replaced by their whole object
            tagSYM *base = s->base;
            if (s != base) {
                for (tagSYM *m = base; m != 0; m = m->equivNext) {
                    SbvClrBit(b, m->key);
                    SbvClrBit(a, m->key);
                }
                SbvSetBit(a, base->key);
                s = base;
            }
            SbvClrBit(b, s->key);
            SbvSetBit(c, s->key);
        }
    }
    SbvFree(tmp);
}
