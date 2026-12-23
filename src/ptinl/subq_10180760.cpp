// PtInlProcessRmdrBlockForBenefit(tagBLOCK *blk, tagBV *A, tagBV *B, tagBV *C):
// for every instruction of the block, classify the symbols of its source and
// destination leaves against the enclosing-symbol set A, the still-to-clear
// set B and the aggregate set C; returns the number of symbols that were new.
// Based on the 2005 compiler's ptinl.c:311, with the 17.00.61030 classification
// read off the listing.

struct tagBV;
struct tagBLOCK;
class Tuple;

struct tagSYM {
    unsigned short ty;             // 0x00: size in low 12 bits, class in 12..16
    unsigned short field_2;        // 0x02
    int field_4;                   // 0x04
    unsigned char kind;            // 0x08
    char field_9[3];
    tagSYM *base;                  // 0x0c: root of the equivalence group
    tagSYM *next;                  // 0x10: next equivalent symbol
    char field_14[0xc];
    unsigned long number;          // 0x20: hash key
    int size;                      // 0x24
    int offset;                    // 0x28
};

class Tuple {
public:
    char field_0[4];
    Tuple *next;                   // 0x04
    char field_8[4];
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char field_e[6];
    int field_14;                  // 0x14
    char field_18[4];
    int field_1c;                  // 0x1c
    int field_20;                  // 0x20
    int field_24;                  // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
};

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void PtInlSetEnclosingSym(tagBV *bits, tagSYM *sym);
tagSYM *PtInlGetEnclosingSym(tagBV *bits, tagSYM *sym);
int PtInlClrOverlappedSyms(tagSYM *sym, tagBV *symbols);

// @ 0x10180760 open 90% regalloc: the block walk and symbol classification are reconstructed from the 2005 source and the 2012 listing; remaining differences are register homes, the 0x14 frame and the profile-split cold block
unsigned __fastcall PtInlProcessRmdrBlockForBenefit(tagBLOCK *blk, tagBV *A, tagBV *B, tagBV *C)
{
    int n = 0;

    for (Tuple *t = blk->first->next; t != blk->last; t = t->next) {
        Tuple *l;
        tagSYM *s;
        if ((t->flags & 1) == 0)
            continue;
        for (l = t->src; l != 0; l = l->next) {
            if ((1 << l->kind) & 0xc) {
                s = (tagSYM *)l->field_24;
            if (s->kind == 5) {
                if (l->kind == 3)
                    s = s->base;
                if (SbvTestBit(C, s->base->number)) {
                    PtInlSetEnclosingSym(A, s);
                    n++;
                    PtInlClrOverlappedSyms(s->base, B);
                } else if (PtInlClrOverlappedSyms(s, B) != 0) {
                    tagSYM *e = PtInlGetEnclosingSym(A, s);
                    unsigned tc = (unsigned)(e->ty >> 12) & 0x1f;
                    if (tc == 6 || tc == 7)
                        SbvSetBit(C, e->base->number);
                    PtInlSetEnclosingSym(A, e);
                }
            } else if (s->kind == 4) {
                if (SbvTestBit(C, s->base->number)) {
                    PtInlSetEnclosingSym(A, s->base);
                    n++;
                    PtInlClrOverlappedSyms(s->base, B);
                }
            } else if (s->kind == 3 || s->kind == 6) {
                PtInlSetEnclosingSym(A, s->base);
                n++;
                PtInlClrOverlappedSyms(s->base, B);
            }
            }
        }
        for (l = t->dst; l != 0; l = l->next) {
            if (l->kind != 2)
                continue;
            s = (tagSYM *)l->field_24;
            if (s->kind == 4) {
                if (SbvTestBit(C, s->base->number)) {
                    PtInlSetEnclosingSym(A, s->base);
                    n++;
                    PtInlClrOverlappedSyms(s->base, B);
                }
            } else if (s->kind == 3 || s->kind == 5 || s->kind == 6) {
                PtInlSetEnclosingSym(A, s->base);
                n++;
                PtInlClrOverlappedSyms(s->base, B);
            }
        }
    }
    return n;
}
