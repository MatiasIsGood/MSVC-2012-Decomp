// @ 0x101a59b0 open 88% regalloc: the original pushes ebx/edi before the block loop and keeps b in ebx, avail in [ebp-8] and the pas count at [ebp-0x14]; ours shrink-wraps the pushes, keeps b in edi and uses a 0x24 frame. The per-tuple src/dst symbol loops, the setjmp/call paths and the seven SbvFree cleanups otherwise line up.
// GetFuncSetjmpInterf: builds the interference info of the setjmp pass,
// interf.obj.
#include "tuple.h"

struct tagBV;
struct tagPAS;
struct tagFUNCINTERF;
struct tagSETJMPLIST;
struct tagPASNODE;
struct tagBLOCK;

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char field_9;                          // +9
    unsigned char field_a;                          // +0xa
    unsigned char field_b;
    tagSYM *base;                                   // +0xc
    tagSYM *equivNext;                              // +0x10
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    unsigned size;                                  // +0x24
    int offset;                                     // +0x28
    char field_2c[0x10];
    unsigned itfNum;                                // +0x3c
};

struct tagBV {
    int head;                                       // +0
    int field_4;
    char field_8;
};

struct tagBLOCK {
    tagBLOCK *next;                                 // +0
    char pad_4[0x18];
    Tuple *first;                                   // +0x1c
    Tuple *end;                                     // +0x20
    char pad_24[8];
    tagBV *field_2c;                                // +0x2c
    tagBV *field_30;                                // +0x30
    tagBV *field_34;                                // +0x34
    tagBV *sjAvail;                                 // +0x38
    tagBV *field_3c;                                // +0x3c
    char pad_40[8];
    tagBV *liveIn;                                  // +0x48
    tagBV *liveOut;                                 // +0x4c
};

struct tagSETJMPLIST {
    tagSETJMPLIST *next;                            // +0
    tagBV *live;                                    // +4
    Tuple *tup;                                     // +8
    tagPAS *pas;                                    // +0xc
    unsigned pasIndex;                              // +0x10
};

struct tagPASNODE {
    tagPAS *sym;                                    // +0
    tagPASNODE *next;                               // +4
};

struct tagPAS {
    tagSYM *sym;                                    // +0
    tagPAS *next;                                   // +4
    int field_8;
    int field_c;
    unsigned count;                                 // +0x10
};

struct tagFUNCINTERF {
    tagPAS *pas;                                    // +0
    tagFUNCINTERF *next;                            // +4
    unsigned pasIndex;                              // +8
};

enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };

extern int tls_index;
struct InterfTls {
    char pad_0[0xec48];
    unsigned pasCount;                              // +0xec48
};
extern __declspec(thread) InterfTls tls_0;
extern int rgbvFreeList[];

char *getmem(unsigned, unsigned);
void SbvSetBit(tagBV *, unsigned);
void SbvClrBit(tagBV *, unsigned);
void SbvOr(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned SbvTestBit(tagBV *, unsigned);
unsigned SbvNext(tagBV *);
tagBV *SbvCreateFrom(tagBV *);
tagBV *BvAllocPbv(tagMEMPOOL);
tagPAS *AddToPas(tagPAS *, tagSYM *, int);
void SymSetAddrTaken(tagSYM *);

tagFUNCINTERF *__fastcall GetFuncSetjmpInterf(tagBLOCK *b, tagSETJMPLIST *sjList, unsigned callNum,
                                             tagBV *addrTaken, tagBV *unused5, tagSYM **map, tagBV *notLive)
{
    tagFUNCINTERF *res = 0;
    unsigned nsyms = callNum;

    for (; b; b = b->next) {
        tagBV *avail = b->sjAvail;
        for (Tuple *t = b->first; t != b->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *l = t->src; l; l = l->next) {
                if (l->kind == 2) {
                    unsigned n = ((tagSYM *)l->sym)->itfNum;
                    if (n)
                        SbvSetBit(avail, n);
                } else if (l->kind == 6)
                    SbvOr(addrTaken, avail);
            }
            for (Tuple *l = t->dst; l; l = l->next) {
                tagSYM *s = (tagSYM *)l->sym;
                if (l->kind == 2 && s->itfNum) {
                    for (tagSYM *m = s->base; m; m = m->equivNext)
                        if (s->offset <= m->offset && s->size + s->offset >= m->size + m->offset)
                            SbvClrBit(avail, m->itfNum);
                    SbvSetBit(avail, s->itfNum);
                }
            }
            if (t->kind == 15) {
                SbvOr(addrTaken, avail);
                tagBV *tmp = BvAllocPbv(TEMP);
                for (tagSETJMPLIST *sj = sjList; sj; sj = sj->next)
                    if (SbvTestBit(sj->live, callNum))
                        SbvOr(sj->live, tmp);
                SbvAnd(avail, tmp);
                SbvMinus(notLive, tmp);
                if (tmp->head) {
                    tagFUNCINTERF *fi = (tagFUNCINTERF *)getmem(7, sizeof(tagFUNCINTERF));
                    Tuple::AppendSrcSymSet(t, tls_0.pasCount);
                    fi->pasIndex = tls_0.pasCount++;
                    for (unsigned n = SbvNext(tmp); n != (unsigned)-1; n = SbvNext(0)) {
                        tagSYM *s = ((tagSYM *)map[n])->base;
                        SymSetAddrTaken(s);
                        tagPAS *list = fi->pas;
                        if (s->kind != 7 && s->kind != 8) {
                            tagPASNODE *p;
                            for (p = (tagPASNODE *)list; p; p = p->next)
                                if (p->sym == (tagPAS *)s)
                                    break;
                            if (!p) {
                                p = (tagPASNODE *)getmem(0, sizeof(tagPASNODE));
                                p->sym = (tagPAS *)s;
                                p->next = (tagPASNODE *)list;
                                list = (tagPAS *)p;
                            }
                        }
                        fi->pas = list;
                    }
                    fi->next = res;
                    res = fi;
                }
                callNum++;
                SbvFree(tmp);
            } else if (t->kind == 19) {
                SbvOr(addrTaken, avail);
                unsigned short in = (unsigned short)t->intrinNum;
                tagSETJMPLIST *sj = sjList;
                for (; sj; sj = sj->next)
                    if (sj->tup == t)
                        break;
                tagBV *tmp = SbvCreateFrom(sj->live);
                SbvOr(avail, tmp);
                if (tmp->head) {
                    Tuple::AppendDstSymSet(t, tls_0.pasCount);
                    sj->pasIndex = tls_0.pasCount++;
                    for (unsigned n = SbvNext(tmp); n != (unsigned)-1; n = SbvNext(0)) {
                        if (n >= nsyms)
                            break;
                        tagSYM *s = ((tagSYM *)map[n])->base;
                        sj->pas = AddToPas(sj->pas, s, 0);
                        if (!SbvTestBit(notLive, s->itfNum))
                            SymSetAddrTaken(s);
                    }
                    SbvFree(tmp);
                }
            }
        }
        if (b->field_2c) SbvFree(b->field_2c); b->field_2c = 0;
        if (b->field_30) SbvFree(b->field_30); b->field_30 = 0;
        if (b->field_34) SbvFree(b->field_34); b->field_34 = 0;
        if (b->sjAvail) SbvFree(b->sjAvail); b->sjAvail = 0;
        if (b->field_3c) SbvFree(b->field_3c); b->field_3c = 0;
        if (b->liveIn) SbvFree(b->liveIn); b->liveIn = 0;
        if (b->liveOut) SbvFree(b->liveOut); b->liveOut = 0;
    }
    return res;
}
