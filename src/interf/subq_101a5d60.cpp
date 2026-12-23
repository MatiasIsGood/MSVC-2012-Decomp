// SetjmpGenAndKill (interf.obj): fills map[itfNum] = SYM and each block's setjmp sets.
#include "tuple.h"

struct tagBV;
struct tagBLOCK;
struct tagSYM;
struct tagBLOCKLIST;

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 8
    char field_9[3];
    tagSYM *base;               // 0xc
    tagSYM *equivNext;          // 0x10
    char field_14[0x10];
    unsigned size;              // 0x24
    int offset;                 // 0x28
    char field_2c[0x10];
    unsigned itfNum;            // 0x3c
    char field_40[0x24];
};
struct tagSYMPOOL {
    tagSYMPOOL *next;           // 0
    tagSYM *bump;               // 4
    char field_8[4];
    tagSYM *slot;               // 0xc
};
struct tagBESymTab {
    char field_0[0x10];
    tagSYMPOOL *poolHead;       // 0x10
};
struct tagBLOCK {
    tagBLOCK *next;             // 0
    char field_4[0x18];
    Tuple *first;               // 0x1c
    Tuple *end;                 // 0x20
    char field_24[8];
    tagBV *sjRef;               // 0x2c
    tagBV *sjUse;               // 0x30
    tagBV *sjDef;               // 0x34
};
struct tagBLOCKLIST {
    tagBLOCK *block;            // 0
    tagBLOCKLIST *next;         // 4
    unsigned callNum;           // 8
};
struct InterfTls {
    char pad[0x11534];
    tagBESymTab *beSymTab;      // 0x11534
};
extern __declspec(thread) InterfTls tls_0;
extern int tls_index;

tagBV *BvAllocPbv(int pool);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
void *__fastcall getmem(int pool, int size);

static __forceinline tagBV *SbvCreateInl(int pool)
{
    tagBV *set = BvAllocPbv(pool);
    *((char *)set + 4) = (char)pool;
    return set;
}

static __forceinline void SjUseAddrTakenInl(tagBV *addrTaken, tagBV *ref, tagBV *use, tagBV *def, tagBV *tmp)
{
    SbvOr(addrTaken, ref);
    SbvCopy(addrTaken, tmp);
    SbvMinus(def, tmp);
    SbvOr(tmp, use);
}

// @ 0x101a5d60 open 91% regalloc: the TLS pool pointer is reached as fs base + 8 + 0x1152c in the original (one extra add), list stays in ebx/esi there while it is spilled here, and the block layout of the setjmp list tail differs 91%
tagBLOCKLIST *__fastcall SetjmpGenAndKill(tagBLOCK *b, unsigned callNum, tagBV *addrTaken,
                                          tagSYM **map, tagBV *notLive)
{
    tagBLOCKLIST *list;
    for (tagSYMPOOL *pool = tls_0.beSymTab->poolHead; pool; pool = pool->next)
        for (tagSYM *s = pool->slot; s < pool->bump; s++)
            if (s->kind != 0x10 && s->itfNum)
                map[s->itfNum] = s;
    tagBV *tmp = SbvCreateInl(9);
    list = 0;
    for (; b; b = b->next) {
        tagBV *ref = SbvCreateInl(9);
        b->sjRef = ref;
        tagBV *use = SbvCreateInl(9);
        b->sjUse = use;
        tagBV *def = SbvCreateInl(9);
        b->sjDef = def;
        for (Tuple *t = b->first; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *l = t->src; l; l = l->next) {
                if (l->kind == 2) {
                    unsigned n = l->sym->itfNum;
                    if (n) {
                        SbvSetBit(ref, n);
                        if (!SbvTestBit(def, n))
                            SbvSetBit(use, n);
                    }
                } else if (l->kind == 6) {
                    SjUseAddrTakenInl(addrTaken, ref, use, def, tmp);
                }
            }
            for (Tuple *l = t->dst; l; l = l->next) {
                tagSYM *s;
                if (l->kind == 2 && (s = l->sym)->itfNum) {
                    for (tagSYM *m = s->base; m; m = m->equivNext) {
                        if (s->offset <= m->offset && s->size + s->offset >= m->size + m->offset) {
                            SbvSetBit(def, m->itfNum);
                            SbvClrBit(ref, m->itfNum);
                        }
                        SbvClrBit(notLive, m->itfNum);
                    }
                    SbvSetBit(ref, s->itfNum);
                }
            }
            if (t->kind == 0xe) {
                SbvSetBit(use, callNum);
                callNum++;
                SjUseAddrTakenInl(addrTaken, ref, use, def, tmp);
            } else if (t->kind == 0x12) {
                unsigned in = t->intrinNum;
                if ((in == 0xdb || in == 0x11e || in == 0x14c) && (!list || list->block != b)) {
                    tagBLOCKLIST *bl = (tagBLOCKLIST *)getmem(8, 0xc);
                    bl->block = b;
                    bl->next = list;
                    list = bl;
                }
                SjUseAddrTakenInl(addrTaken, ref, use, def, tmp);
            }
        }
        if (list && list->block == b)
            list->callNum = callNum;
    }
    SbvFree(tmp);
    return list;
}
