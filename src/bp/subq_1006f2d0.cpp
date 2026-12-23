// build: ltcg
// Post-dominator sets of the blocks of a function, as bit vectors (bp.obj).
struct tagFUNC;
struct tagBLOCK;
struct tagBV;

extern int tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
extern unsigned long BIT_masks[];
extern unsigned long g_100013b4[];
char *getmem(unsigned pool, unsigned size);

struct ThreadState {
    char field_0[0xb9c0];
    tagBV **field_b9c0;         // 0xb9c0: post-dominator bit vector per block
    char field_b9c4[0xdc50 - 0xb9c4];
    int field_dc50;            // 0xdc50: block count
};

struct tagBLOCK {
    tagBLOCK *next;            // 0x00
    char field_4[8];
    int field_c;               // 0x0c
    char field_10[0xa8];
    int number;                // 0xb8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;       // 0x08
};

struct tagBV {
    unsigned long *bits;       // 0
    unsigned field_4;          // 4
};

tagBV *__fastcall BvAllocPbv(int);
tagBV *__fastcall FbvCreate(int, int);
void __fastcall FbvSetAll(tagBV *, int);
void __fastcall FbvSetBit(tagBV *, int);
void __fastcall BvFreePbv(tagBV *);

// @ 0x1006f2d0 open 62% other: post-dominator fixed-point loop reconstructed from the listing; successor walk and bit-vector word counts approximate
void __fastcall PogoFindPostDominators(tagFUNC *func)
{
    ThreadState *tls = (ThreadState *)((void **)__readfsdword(0x2c))[tls_index];
    int n = tls->field_dc50;
    tls->field_b9c0 = (tagBV **)getmem(8, n * 4);

    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        tagBV *bv = BvAllocPbv(2);
        bv->field_4 |= n << 8;
        bv->bits = (unsigned long *)getmem(2, ((n + 0x3f) >> 6) * 8);
        tls->field_b9c0[b->number] = bv;
        if (b->field_c == 0)
            FbvSetAll(bv, n);
        else
            FbvSetBit(bv, b->number);
    }

    tagBV *all = FbvCreate(2, n);
    int changed = 0;
    do {
        changed = 0;
        for (tagBLOCK *b = func->graph->first->next; b; b = b->next) {
            if (b->field_c == 0)
                continue;
            tagBV *bv = tls->field_b9c0[b->number];
            unsigned blocks = (bv->field_4 >> 8 + 0x3f) >> 6;
            (void)blocks;
            // intersect `all` with the successors' sets
            unsigned words = ((n + 0x3f) >> 6);
            unsigned long *dst = all->bits;
            for (tagBLOCK *s = (tagBLOCK *)b->field_c; s; s = (tagBLOCK *)s->next) {
                tagBV *sb = tls->field_b9c0[s->number];
                unsigned long *src = sb->bits;
                for (unsigned i = 0; i < words; i++) {
                    dst[i] &= src[i];
                }
            }
            unsigned idx = b->number;
            dst = all->bits;
            dst[idx >> 6] |= BIT_masks[idx & 0x3f];
            dst[idx >> 6 + 1] |= g_100013b4[idx & 0x3f];
            tagBV *target = tls->field_b9c0[b->number];
            unsigned prevWords = target->field_4 >> 8;
            if (((unsigned)(all->field_4 >> 8)) != prevWords) {
                changed = 1;
            } else {
                int same = 1;
                unsigned long *p = target->bits;
                unsigned long *q = all->bits;
                for (unsigned i = 0; i < words; i++)
                    if (p[i] != q[i]) { same = 0; break; }
                if (!same)
                    changed = 1;
            }
            if (changed) {
                unsigned long *d = target->bits;
                unsigned long *s = all->bits;
                for (unsigned i = 0; i < words; i++) {
                    d[i] = s[i];
                }
            }
        }
    } while (changed);
    BvFreePbv(all);
}
