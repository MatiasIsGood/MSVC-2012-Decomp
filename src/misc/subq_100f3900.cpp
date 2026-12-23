// MscGlobalCtorOpt (misc.obj): a function that only runs static initializers (stores of
// constants/addresses into globals) is folded into the data; returns 1 when it is dead.
#include "tuple.h"

struct tagSYM;
struct tagBLOCK;
struct tagARC;
struct INITIL {
    INITIL *next;                   // 0x00
    int kind;                       // 0x04
    int f0c;                        // 0x0c
    int f10;                        // 0x10
    INITIL *sub;                    // guess
};
struct tagFUNC {
    void *entry;                    // 0x00
    int field_4;
    void *fg;                       // 0x08
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *preds;                  // 0x08
    tagARC *succs;                  // 0x0c
    char pad_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char pad_24[0x84];
    void *dom;                      // 0xa8
    char pad_ac[0xc];
    unsigned number;                // 0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

#define AT32(p, o) (*(int *)((char *)(p) + (o)))
#define AT8(p, o)  (*(unsigned char *)((char *)(p) + (o)))
#define AT16(p, o) (*(unsigned short *)((char *)(p) + (o)))

extern __declspec(thread) char tls_8[];
extern Tuple *DAT_10d19450;
extern Tuple *DAT_10d19454;
extern Tuple *FreeGAllocSymList;
extern int DbCtors;
extern int DbCtorInstrs;
extern int DbCtorDeadInstrs;
extern int DbDeadCtors;
extern int Ltcg;
extern int Wvm_flag;

int __fastcall FbvTestBit(void *bv, unsigned n);
int __fastcall ItfMovableInRange(Tuple *a, Tuple *b, Tuple *c);
INITIL *__fastcall new_init(int kind);
INITIL **__fastcall MscDoInitIl(Tuple *leaf, int count, INITIL **tail, int size);
void __fastcall put_init(INITIL *in);
void __fastcall SsrSegmap(void *ssr);
void __fastcall SsrRemoveFromGAllocSymList(void *ssr, void *list);
void __fastcall to_be_emitted(void *sym);
void __fastcall TupRemoveDst(Tuple *t, Tuple *d);
void __fastcall SduRemoveNoEffect(Tuple *t, int flag);
void __fastcall SsrFree(void *ssr);
int __fastcall ModGetL1KeyFromL2Key(int key);
void __fastcall CgRemoveFromOrderList(Tuple *t);
void __fastcall SsrRemoveFromDynamicInit(Tuple *t);
int __fastcall FindInitializerSymbol(void *a, void *b);
void __fastcall consider_initializer(void *a);
void __fastcall Release(void *a);
void __fastcall free_init(INITIL *in);
int __fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);
void *__fastcall getmem(int pool, unsigned size);

// @ 0x100f3900 open 35% partial: main store-folding loop and dead-ctor removal adapted from the 2005 misc.c with the 2012 callees (new_init, MscDoInitIl, put_init, to_be_emitted, SsrSegmap, SduRemoveNoEffect); the memcpy-intrinsic and partial-aggregate splice paths are condensed or missing
int __fastcall MscGlobalCtorOpt(tagFUNC *f)
{
    char *state = tls_8;
    void *e = f->entry;
    Tuple *t;
    Tuple *end;
    Tuple *last;
    int left = 0;
    Tuple *n;

    __assume(state != 0);
    if ((AT32(e, 0x50) & 0x400000) != 0)
        return 0;
    DbCtors++;
    n = FreeGAllocSymList != 0 ? (Tuple *)FreeGAllocSymList : (Tuple *)getmem(4, 8);
    if (FreeGAllocSymList != 0) {
        FreeGAllocSymList = (Tuple *)AT32(n, 0);
        AT32(n, 4) = 0;
    }
    AT32(n, 4) = (int)e;
    AT32(n, 0) = (int)DAT_10d19454;
    DAT_10d19454 = n;
    last = 0;
    for (n = DAT_10d19450; n != 0; n = n->next)
        last = n;
    end = (Tuple *)AT32(((tagFLOWGRAPH *)(*(void **)((char *)f + 8)))->last, 0x20);
    for (t = ((tagFLOWGRAPH *)(*(void **)((char *)f + 8)))->first->first; t != end;) {
        Tuple *nx = t->next;
        if (t->kind != 0x19 && (t->flags & 1) != 0) {
            unsigned op = t->opcode;
            DbCtorInstrs++;
            left++;
            if (op == 0x510 || op == 0x525 || (t->kind == 0x12 && AT16(t, 0x30) == 0xad)) {
                Tuple *dst;
                Tuple *src;
                tagSYM *gsym = 0;
                int count = 1;
                unsigned size;
                if (t->kind == 0x12 && AT16(t, 0x30) == 0xad) {
                    Tuple *a0 = (Tuple *)AT32(t->src, 0);
                    dst = (Tuple *)AT32(AT32(AT32(a0, 0x18), 0x14), 0x28);
                    src = (Tuple *)((Tuple *)AT32(AT32(AT32(AT32(*(unsigned *)AT32(a0, 0), 0x18), 0x14), 0x28), 0x18), 0);
                    size = 1;
                } else {
                    dst = t->dst;
                    src = t->src;
                    size = dst->type.bits & 0xfff;
                    if (dst->kind == 2 && (Wvm_flag == 0 || src->kind != 0x1d))
                        gsym = (tagSYM *)dst->sym;
                }
                if (gsym != 0 && (AT32(gsym, 0x20) & 0x20000000) == 0 && (AT32(gsym, 0x20) & 0x800) == 0
                    && FbvTestBit(((tagBLOCK *)AT32(f->fg, 4))->dom, ((tagBLOCK *)AT32(f->fg, 4))->number) != 0
                    && (DAT_10d19450 == 0 || ItfMovableInRange(DAT_10d19450, last, t) != 0)) {
                    INITIL *in = new_init(0);
                    in->f10 = AT32(gsym, 0x28);
                    in->f0c = AT32(dst, 0x24);
                    AT32(gsym, 0x20) |= 0x80;
                    if (count * size != 0)
                        MscDoInitIl(src, size, &in->sub, count);
                    *(void **)&state[0x850] = (void *)AT32(gsym, 8);
                    put_init(in);
                    *(void **)&state[0x850] = (void *)AT32(e, 8);
                    if ((AT32(gsym, 0x20) & 0x200) == 0 || (AT8(AT32(gsym, 0xc), 0x53) & 0x80) != 0) {
                        if ((AT32(gsym, 0x20) & 0x20) != 0 && Ltcg != 0)
                            SsrFree((void *)AT32(gsym, 0xc));
                        AT32(gsym, 0x37) = (AT32(gsym, 0x37) & 0xfffebfff) | 0x8000;
                        AT32(gsym, 0xc) = 0;
                        SsrSegmap((void *)gsym);
                    }
                    if (AT8(gsym, 0x30) == 1 && (AT32(gsym, 0x20) & 0x4000) != 0) {
                        AT32(gsym, 0x20) &= 0xffffbfff;
                        SsrRemoveFromGAllocSymList((void *)gsym, (void *)((char *)AT32(gsym, 8) + 0x20));
                    }
                    to_be_emitted(gsym);
                    left -= (op == 0x510) ? 1 : (op != 0x525 ? 4 : 1);
                    DbCtorDeadInstrs += (op == 0x510) ? 1 : 1;
                    if (t->dst != 0)
                        TupRemoveDst(t, t->dst);
                    SduRemoveNoEffect(t, 1);
                }
            }
        }
        t = nx;
        if (nx == end)
            break;
    }
    if (left != 0)
        return left == 0;
    {
        int key = AT32(e, 0x28);
        Tuple *m;
        if (Ltcg != 0)
            key = ModGetL1KeyFromL2Key(key);
        m = (Tuple *)AT32(*(void **)&state[0x850], 0x24);
        while (m != 0 && (AT32(AT32(m, 4), 0x33) == 0 || AT32(AT32(AT32(AT32(m, 4), 0x33), 4), 8) != (unsigned)key))
            m = (Tuple *)AT32(m, 0);
        DbDeadCtors++;
        if ((AT8(AT32(m, 4), 0x32) & 3) == 0) {
            Tuple *h;
            AT8(AT32(m, 4), 0x32) |= 1;
            AT8(AT32(m, 4), 0x32) |= 2;
            h = (Tuple *)AT32(*(void **)&state[0x850], 0x24);
            if (m == h) {
                AT32(*(void **)&state[0x850], 0x24) = AT32(m, 0);
            } else {
                Tuple *p = (Tuple *)AT32(h, 0);
                for (; p != m; p = (Tuple *)AT32(p, 0))
                    h = p;
                AT32(h, 0) = AT32(m, 0);
            }
            AT32(m, 0) = 0;
            AT32(m, 0) = (int)FreeGAllocSymList;
            FreeGAllocSymList = m;
            if (AT32(e, 0x88) != 0) {
                Tuple *cg = (Tuple *)AT32(e, 0x88);
                if (AT32(cg, 0x1c) != 0) {
                    *(unsigned *)AT32(cg, 0x1c) = AT32(cg, 0x18);
                    if (AT32(cg, 0x18) != 0)
                        AT32(AT32(cg, 0x18), 0x1c) = AT32(cg, 0x1c);
                }
                AT32(cg, 0x18) = 0;
                AT32(cg, 0x1c) = 0;
            }
            if (AT32(e, 0x94) != 0 && (AT32(e, 0x37) & 0x80000) == 0) {
                Tuple *o = (Tuple *)AT32(e, 0x94);
                AT32(o, 0x50) &= 0xffffffdf;
                if (AT32(o, 0x88) != 0) {
                    Tuple *cg = (Tuple *)AT32(o, 0x88);
                    if (AT32(cg, 0x1c) != 0) {
                        *(unsigned *)AT32(cg, 0x1c) = AT32(cg, 0x18);
                        if (AT32(cg, 0x18) != 0)
                            AT32(AT32(cg, 0x18), 0x1c) = AT32(cg, 0x1c);
                    }
                    AT32(cg, 0x18) = 0;
                    AT32(cg, 0x1c) = 0;
                }
            }
            AT8(e, 0x32) &= 0xfc;
            return left == 0;
        }
    }
    return 0;
}
