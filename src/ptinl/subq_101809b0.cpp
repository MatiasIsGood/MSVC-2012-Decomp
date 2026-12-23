// Computes the gen/kill sets of a function's parameters for the inline pass.
struct tagBV;

class Tuple {
public:
    char pad_00[4];
    Tuple *next;             // 0x04
    unsigned long opcode;    // 0x08
    unsigned char kind;      // 0x0c
    unsigned char flags;     // 0x0d
    char pad_0e[2];
    unsigned type;           // 0x10
    char pad_14[4];
    Tuple *prev;             // 0x18
    char pad_1c[8];
    struct tagSYM *sym;      // 0x24
    char pad_28[4];
    Tuple *formals;          // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
};

struct tagSYM {
    char field_0[8];
    unsigned char storage;   // 0x08
    char field_9[3];
    struct tagSYM *base;     // 0x0c
    struct tagSYM *nextEquiv; // 0x10
    char field_14[4];
    Tuple *def;              // 0x18
    char field_1c[4];
    unsigned number;         // 0x20
    unsigned size;           // 0x24
    long offset;             // 0x28
};

struct tagBLOCK {
    struct tagBLOCK *next;   // 0x00
    char pad_04[0x14];
    int flags;               // 0x18
    Tuple *first;            // 0x1c
    Tuple *end;              // 0x20
    char pad_24[8];
    tagBV *inlUse;           // 0x2c
    tagBV *inlAddr;          // 0x30
    tagBV *rmdUse;           // 0x34
    char pad_38[8];
    tagBV *rmdDef;           // 0x40
    tagBV *rmdOut;           // 0x44
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char pad_00[4];
    struct tagSYM *retSym;   // 0x04
    tagFLOWGRAPH *graph;     // 0x08
};

tagSYM *__fastcall SSGetBESym(tagSYM *sym);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int);
void __fastcall PtInlSetEnclosingSym(tagBV *set, tagSYM *sym);

// @ 0x101809b0 open 85%
void __fastcall PtInlParamsGenKill(tagFUNC *f, tagBV *enclosing)
{
    tagBV *entrySet = f->graph->first->inlUse;
    Tuple *entryT = Tuple::FindNext(f->graph->first->first, 0x17);
    if (f->retSym != 0)
        SbvSetBit(entrySet, SSGetBESym(f->retSym)->number);
    for (Tuple *fm = entryT->formals; fm != 0; fm = fm->next) {
        tagSYM *s = fm->sym;
        for (tagSYM *m = s->base; m != 0; m = m->nextEquiv)
            if (s->offset <= m->offset && s->offset + s->size >= m->offset + m->size)
                SbvSetBit(entrySet, m->number);
    }
    for (tagBLOCK *g = f->graph->first; g != 0; g = g->next) {
        int isRm = g->flags & 2;
        int isInl = g->flags & 1;
        for (Tuple *t = g->end->prev; t != g->first; t = t->prev) {
            Tuple *l;
            if (!(t->flags & 1))
                continue;
            for (l = t->dst; l != 0; l = l->next) {
                if (l->kind != 2)
                    continue;
                tagSYM *s = l->sym;
                if (s->storage < 3 || s->storage > 6)
                    continue;
                for (tagSYM *m = s->base; m != 0; m = m->nextEquiv) {
                    if (s->offset <= m->offset && s->offset + s->size >= m->offset + m->size) {
                        if (isInl) {
                            if (s->storage == 3 && s->def == 0)
                                SymPromoteTmpvar(s, 0);
                            SbvSetBit(g->inlUse, m->number);
                        }
                        if (isRm) {
                            SbvSetBit(g->rmdDef, m->number);
                            SbvClrBit(g->rmdUse, m->number);
                        }
                    }
                }
                if (isRm) {
                    PtInlSetEnclosingSym(enclosing, s);
                    SbvSetBit(g->rmdOut, s->base->number);
                }
            }
            for (l = t->src; l != 0; l = l->next) {
                if (!((1 << l->kind) & 0xc))
                    continue;
                tagSYM *s = l->sym;
                if (s->storage < 3 || s->storage > 6)
                    continue;
                if (l->kind == 4) {
                    s = s->base;
                    if (isInl)
                        SbvSetBit(g->inlAddr, s->number);
                }
                if (isRm) {
                    PtInlSetEnclosingSym(enclosing, s);
                    SbvSetBit(g->rmdOut, s->base->number);
                    for (tagSYM *m = s->base; m != 0; m = m->nextEquiv)
                        if (s->offset <= m->offset && s->offset + s->size >= m->offset + m->size)
                            SbvSetBit(g->rmdUse, m->number);
                }
            }
        }
    }
}
