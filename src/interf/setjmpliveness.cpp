// Scan each block backwards. A complete overwrite kills a symbol, whereas
// any overlap with a live symbol is enough to include it in a setjmp copy.
struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *first;
    tagSYM *next;
    char pad_14[0x10];
    int size;
    int offset;
    char pad_2c[0x10];
    unsigned index;
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char pad_e[0xa];
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;
    char pad_38[0x10];
    unsigned short intrinsic;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *begin;
    Tuple *end;
    char pad_24[0x28];
    tagBV *live;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    unsigned nextBit;
};
struct tagSETJMPLIST {
    tagSETJMPLIST *next;
    tagBV *snapshot;
    Tuple *site;
    void *symbols;
    unsigned index;
};
char *__fastcall getmem(unsigned, unsigned);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
unsigned long __fastcall SbvNext(tagBV *);

// @ 0x101ab500 open 94% layout: the reverse walk, intrinsic tests and snapshot expansion have different block placement
tagSETJMPLIST *__fastcall GetSetjmpLiveness(tagBLOCKLIST *blocks, tagBV *bv, unsigned limit, tagSYM **syms)
{
    tagSETJMPLIST *list = 0;
    for (; blocks; blocks = blocks->next) {
        tagBV *live = blocks->block->live;
        unsigned nextBit = blocks->nextBit;
        for (Tuple *t = blocks->block->end; t != blocks->block->begin; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *d = t->dst; d; d = d->next) {
                if (d->kind == 2 && d->sym->index) {
                    tagSYM *def = d->sym;
                    for (tagSYM *s = def->first; s; s = s->next)
                        if (def->offset <= s->offset && def->offset + def->size >= s->offset + s->size)
                            SbvClrBit(live, s->index);
                }
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (s->kind == 2) {
                    if (s->sym->index)
                        SbvSetBit(live, s->sym->index);
                } else if (s->kind == 6) {
                    SbvOr(live, bv);
                }
            }
            if (t->kind == 14) {
                SbvSetBit(live, --nextBit);
                SbvOr(live, bv);
            } else if (t->kind == 18) {
                if (t->intrinsic == 0xdb || t->intrinsic == 0x11e || t->intrinsic == 0x14c) {
                    tagSETJMPLIST *item = (tagSETJMPLIST *)getmem(8, sizeof(tagSETJMPLIST));
                    item->site = t;
                    item->snapshot = SbvCreateFrom(live);
                    for (unsigned i = SbvNext(live); i != ~0u && i < limit; i = SbvNext(0)) {
                        tagSYM *s = syms[i];
                        for (tagSYM *p = s->first; p; p = p->next)
                            if (p == s || (s->offset < p->offset + p->size && p->offset < s->offset + s->size))
                                SbvSetBit(item->snapshot, p->index);
                    }
                    item->next = list;
                    list = item;
                }
                SbvOr(live, bv);
            }
        }
    }
    return list;
}
