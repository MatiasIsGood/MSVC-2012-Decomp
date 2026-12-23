// PtInlComputeReachingAddresses (ptinl.obj): per selected block, the addresses (by symbol key) that reach it
// and, per call, the address-taken variables visible at it.
// 2005 skeleton: MSVC-2005-Decomp/c2/ptinl.c line 3117 (10bc9aa0).

struct tagFUNC;
struct tagARC;
struct tagBV;

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char allocationFlags;                  // 0xe
    unsigned char field_f;
    unsigned type;                                  // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {
        void *field_24;                             // 0x24
        struct tagSYM *sym;
    };
    union {
        __int64 value;
        struct {
            int offset;
            union { int field_2c; struct tagSYM *valueSym; };
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 8
    char field_9[3];
    struct tagSYM *base;                            // 0xc
    char field_10[0x10];
    unsigned key;                                   // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0
    tagBLOCK *prev;                                 // 4
    tagARC *incoming;                               // 8
    tagARC *outgoing;                               // 0xc
    char field_10[8];
    unsigned flags;                                 // 0x18
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
    char field_24[0x20];
    tagBV *field_44;                                // 0x44
};

struct tagARC {
    tagARC *nextOut;                                // 0
    tagARC *nextIn;                                 // 4
    tagBLOCK *source;                               // 8
    tagBLOCK *destination;                          // 0xc
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    struct tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
};

struct tagBV {
    int count;
    unsigned bits[2];
    unsigned char pool;                             // 4
};

enum tagMEMPOOL;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
int __fastcall SbvCmp(tagBV *, tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned);
tagBV *__fastcall PtInlSbvDup(tagBV *);
void __fastcall PtInlSetLocalMemSet(Tuple *, tagBV *);

// @ 0x1017d850 open 92% other: all three passes (per-block address sets, the reaching fixpoint with SbvOr/SbvCmp/SbvCopy, and the per-instruction local-memory sets) are in place; the remaining differences are the exact operand-kind tests in the third walk and the block layout (the original's rare blocks are in the cold area at 102b254b)
void __fastcall PtInlComputeReachingAddresses(tagFUNC *f)
{
    tagBLOCK *g;
    tagBV *tmp;
    int changed;

    for (g = f->graph->first; g != 0; g = g->next) {
        if ((g->flags & 1) == 0)
            continue;
        tagBV *s = BvAllocPbv((tagMEMPOOL)9);
        s->pool = 9;
        for (Tuple *t = g->marker->next; t != g->last; t = t->next) {
            if ((t->flags & 1) == 0)
                continue;
            for (Tuple *l = t->src; l != 0; l = l->next)
                if (l->kind == 3 && (l->sym->kind == 4 || l->sym->kind == 3 || l->sym->kind == 5 || l->sym->kind == 6))
                    SbvSetBit(s, l->sym->base->key);
        }
        g->field_44 = s;
    }
    tmp = BvAllocPbv((tagMEMPOOL)9);
    do {
        changed = 0;
        for (g = f->graph->first; g != 0; g = g->next) {
            if ((g->flags & 1) == 0)
                continue;
            SbvFreeList(tmp);
            for (tagARC *p = g->incoming; p != 0; p = p->nextIn)
                if ((g->flags & 1) != 0)
                    SbvOr(tmp, p->source->field_44);
            SbvOr(tmp, g->field_44);
            if (SbvCmp(tmp, g->field_44) == 0) {
                SbvCopy(g->field_44, tmp);
                changed = 1;
            }
        }
    } while (changed);
    for (g = f->graph->first; g != 0; g = g->next) {
        if ((g->flags & 1) == 0)
            continue;
        SbvFreeList(tmp);
        for (tagARC *p = g->incoming; p != 0; p = p->nextIn)
            if ((p->source->flags & 1) != 0)
                SbvOr(tmp, p->source->field_44);
        for (Tuple *t = g->marker->next; t != g->last; t = t->next) {
            if ((t->flags & 1) == 0)
                continue;
            t->field_2c = 0;
            if (t->kind == 0xe || t->kind == 0x12)
                t->field_24 = PtInlSbvDup(tmp);
            for (Tuple *l = t->src; l != 0; l = l->next) {
                if (l->kind == 3) {
                    if (l->sym->kind == 4 || l->sym->kind == 3 || l->sym->kind == 5 || l->sym->kind == 6)
                        SbvSetBit(tmp, l->sym->base->key);
                } else if ((l->kind == 5 || l->kind == 6) && t->field_24 == 0) {
                    PtInlSetLocalMemSet(t, tmp);
                }
            }
            for (Tuple *l = t->dst; l != 0; l = l->next)
                if ((l->kind == 5 || l->kind == 6) && t->field_24 == 0)
                    PtInlSetLocalMemSet(t, tmp);
        }
    }
    SbvFreeList(tmp);
    SbvFree(tmp);
}

