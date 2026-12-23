// @ 0x10180510 open 85% frame: the original reserves 0x24 where this build reserves 0x2c, and the block layout differs (the original moves the class-6/7 formal path and several loop-back blocks out of line); the main 2005-source structure - formal walk, benefit processing, remainder loop and parameter map - is otherwise reproduced.
struct tagSYM;
struct tagTUPLE;
struct tagBLOCK;
struct tagARC;
struct tagBV;
struct tagGNODE;
struct tagFGRAPH;
struct tagCGNODE;

struct TupleType { unsigned bits; unsigned BaseType() const { return (bits >> 12) & 0x1f; } };
struct tagSYM {
    TupleType type;            // 0x00
    char field_4[8];
    tagSYM *base;              // 0x0c
    tagSYM *equivNext;         // 0x10
    char field_14[0xc];
    unsigned long key;         // 0x20
    char field_24[4];
    unsigned char kind;        // 0x28
};
struct tagARC {
    tagARC *next_succ;         // 0x00
    tagARC *next_pred;         // 0x04
    tagBLOCK *src;             // 0x08
    tagBLOCK *dst;             // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;            // 0x00
    char field_4[4];
    tagARC *preds;             // 0x08
    char field_c[0x0c];
    unsigned flags;            // 0x18
    tagTUPLE *first;              // 0x1c
    char field_20[0x88];
    tagBV *reach;              // 0xa8
    char field_ac[0xc];
    int number;                // 0xb8
};
struct tagGNODE {
    tagGNODE *next;            // 0x00
    char field_4[0x14];
    unsigned flags;            // 0x18
};
struct tagGRAPH {
    tagGNODE *first;           // 0x00
    tagGNODE *last;            // 0x04
};
struct tagFGRAPH {
    tagGRAPH g;                // 0x00
};
struct tagENTRY {
    char field_0[0x58];
    tagCGNODE *cg;             // 0x58
};
struct tagFUNC {
    tagENTRY *entry;           // 0x00
    tagSYM *retSym;            // 0x04
    tagFGRAPH *fg;             // 0x08
};
struct tagBLOCKLIST {
    tagBLOCK *block;           // 0x00
    tagBLOCKLIST *next;        // 0x04
};
struct tagBV {
    unsigned *head;            // 0x00
    unsigned char field_4;     // 0x04
};
struct SbvIter {
    tagBV *bv;                 // 0x00
    unsigned word;             // 0x04
    unsigned bit;              // 0x08
};
struct PTINLBU {
    tagBV *params;             // 0x00
    unsigned *weights;         // 0x04
    int cost;                  // 0x08
    unsigned mask;             // 0x0c
};
struct tagCGNODE {
    char field_0[0x9a];
    PTINLBU *bu;               // 0x9a
};
struct tagTUPLE {
    char field_0[4];
    tagTUPLE *next;            // 0x04
    unsigned opcode;           // 0x08
    unsigned char kind;        // 0x0c
    char field_d[0x17];
    tagSYM *sym;               // 0x24
    char field_28[4];
    union { int field_2c; tagTUPLE *formals; };
};


extern __declspec(thread) char tls_8[];
extern __declspec(thread) int tls_eb34;    // PtInlParamCost
extern int tls_index;

tagBV *__fastcall BvAllocPbv(unsigned bits);
tagBV *__fastcall SbvCreateInl(unsigned);
tagBV *__fastcall SbvCreate(unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned);
void __fastcall SbvFreeInl(tagBV *);
unsigned __fastcall SbvCount(tagBV *);
unsigned __fastcall SbvNextEx(tagBV *, SbvIter *);
tagSYM *__fastcall SymKeyToSym(unsigned);
char *__fastcall getmem(unsigned pool, unsigned size);
void *__cdecl memset(void *, int, unsigned);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);
tagTUPLE *__fastcall FindNext(tagTUPLE *, unsigned char);
void __fastcall PtInlProcessInlBlockForBenefit(tagBLOCK *, tagBV *, tagBV *, tagTUPLE *, int *);
int __fastcall PtInlProcessRmdrBlockForBenefit(tagBLOCK *, tagBV *, tagBV *, tagBV *);
#define CG_BU(cg) ((cg)->bu)

void __fastcall PtInlBUParamInfo(tagFUNC *f, tagBLOCKLIST *shape, tagBV *a, tagBV *b)
{
    tagGNODE *g;
    tagARC *arc;
    tagBLOCK *inlRoot = 0;
    tagBV *c;
    tagTUPLE *entryT;
    tagTUPLE *fm;
    int nparams = 0;
    int *counts;
    tagBLOCK *blk;
    int rmdr = 0;
    int cost;
    tagBV *params;
    SbvIter it;
    unsigned k;
    PTINLBU *bu = CG_BU(f->entry->cg);

    for (g = f->fg->g.first; g != 0; g = g->next)
        if (g->flags & 1)
            g->flags &= ~4u;
    for (arc = shape->block->preds; arc != 0; arc = arc->next_pred) {
        inlRoot = arc->src;
        if ((inlRoot->flags & 1) == 0)
            break;
    }
    c = SbvCreateInl(8);
    entryT = FindNext(((tagBLOCK *)f->fg->g.first)->first, 0x17);
    for (fm = entryT->formals; fm != 0; fm = fm->next) {
        tagSYM *base = fm->sym->base;
        if (base->type.BaseType() == 6 || base->type.BaseType() == 7) {
            SbvSetBit(b, base->key);
        } else {
            tagSYM *m;
            for (m = base; m != 0; m = m->equivNext)
                SbvSetBit(c, m->key);
        }
        nparams++;
    }
    if (f->retSym != 0) {
        SbvSetBit(c, f->retSym->key);
        nparams++;
    }
    if (nparams < 1) {
        counts = 0;
    } else {
        counts = (int *)getmem(0x12, nparams * 4);
        memset(counts, 0, nparams * 4);
    }
    PtInlProcessInlBlockForBenefit(inlRoot, c, b, entryT, counts);
    bu->weights = (unsigned *)counts;
    for (blk = (tagBLOCK *)f->fg->g.first; ; ) {
        tagBLOCKLIST *s;
        if (((c->head == 0) && (b->head == 0)) || blk == (tagBLOCK *)f->fg->g.last)
            break;
        for (s = shape; s != 0; s = s->next) {
            if (FbvTestBit(blk->reach, s->block->number)) {
                rmdr += PtInlProcessRmdrBlockForBenefit(blk, a, c, b);
                break;
            }
        }
        blk = blk->next;
    }
    cost = SbvCount(a);
    bu->cost = cost * tls_eb34 + 1 + rmdr;
    params = SbvCreate(0x12);
    for (k = SbvNextEx(b, &it); k != (unsigned)-1; k = SbvNextEx(0, &it)) {
        tagSYM *s = SymKeyToSym(k);
        if (s->kind == 5) {
            unsigned idx = 0;
            for (fm = entryT->formals; fm != 0; fm = fm->next, idx++)
                if (fm->sym->base == s->base)
                    break;
            SbvSetBit(params, idx);
        }
    }
    bu->params = params;
    SbvFreeInl(c);
}


