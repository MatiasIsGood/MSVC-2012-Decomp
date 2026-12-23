// mdmisc.obj and lur.obj: XMM retype-fault avoidance, MSIL instruction optimisation and loop conversion hoisting.
#include "tuple.h"

// The back-end symbol, as far as these functions read it.
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b;
    tagSYM *field_c;                // c
    TupleType type;                 // 10
    char pad_14[4];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
    char pad_24[4];
    tagSYM *field_28;               // 28
};

// The view of a function the lowering passes walk.
struct MdFuncInner { char pad[0x1c]; Tuple *first; };
struct MdFuncWrap { MdFuncInner *body; };
struct tagFUNC { char pad[8]; MdFuncWrap *field_8; };

extern TupleType g_103fa818;
extern TupleType g_103fa820;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// @ 0x1018b290 open 91%
void __fastcall MdmAvoidRetypeFaults(tagFUNC *func)
{
    for (Tuple *t = func->field_8->body->first; t; t = t->next) {
        switch (t->opcode) {
        case 0x5a: case 0x5b: case 0x5e: case 0x62: case 0x201: case 0x218:
        case 0x294: case 0x295: case 0x2f3: case 0x2f4: case 0x2f7: case 0x2fb:
        case 0x3cd: case 0x3d3: case 0x3d7: case 0x3d8:
            if ((t->type.bits & 0x1f000) == 0x5000) {
                Tuple *src = t->src;
                if (src->kind == 1) {
                    tagSYM *reg = src->reg;
                    unsigned long n = reg->field_20;
                    if ((n <= 0x7f && n >= 0x70) || (n >= 0x90 && n <= 0x15f)) {
                        unsigned short size = (unsigned short)(src->type.bits & 0xfff);
                        if (size < 0x10) {
                            TupleType *ty = size == 8 ? &g_103fa820 : &g_103fa818;
                            Tuple::ReplaceSrc(t, src,
                                Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(reg, 0)->field_20, *ty));
                        }
                    }
                }
            }
            break;
        case 0x67: {
            Tuple *dst = t->dst;
            if (dst->kind != 1 || (dst->type.bits & 0x1f000) != 0x5000)
                break;
            tagSYM *reg = dst->reg;
            int stop = 0;
            int tried = 0;
            for (Tuple *p = t->prev; p && !stop; p = p->prev) {
                if (p->kind == 0x19 || p->kind == 0x1a)
                    break;
                if (!(p->flags & 1))
                    continue;
                Tuple *q = p->src;
                while (!stop && (q || !tried)) {
                    if (!q) {
                        tried = 1;
                        q = p->dst;
                        continue;
                    }
                    if (q->kind == 1) {
                        tagSYM *r = q->reg;
                        if (r->field_c == reg->field_c) {
                            if (r->field_20 == reg->field_20 ||
                                q->type.bits == g_103fa818.bits) {
                                stop = 1;
                            } else {
                                Tuple *phys = Tuple::MakePhysReg(reg->field_c->field_20, g_103fa818);
                                Tuple::MakeBinary(0x2b7, g_103fa818, phys, phys, phys,
                                                  Tuple::InsertBefore, t);
                                stop = 1;
                            }
                        }
                    }
                    q = q->next;
                }
            }
            break;
        }
        }
    }
}

// ---- lur.obj ----

// A back-end symbol, as lur.obj's loop code reads it.
struct LurSym {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b[0xd];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
};

// A basic block: the links of the loop's block chain and its tuple list.
struct tagBLOCK {
    tagBLOCK *field_0;              // 0
    tagBLOCK *next;                 // 4
    char pad_8[0x14];
    Tuple *field_1c;                // 1c
    Tuple *field_20;                // 20
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;             // 10
    tagBLOCK *header;               // 14
    tagBLOCK *latch;                // 18
    char pad_1c[0x24];
    int field_40;                   // 40
    char pad_44[8];
    unsigned char flags_4c;         // 4c
};

extern int RegAttrib[];

void __fastcall LurHoistAddr(tagLOOP *, Tuple *, int);
int __fastcall LurInvariantTree(tagLOOP *, Tuple *, int);
Tuple *__fastcall LurFindInIvHash(Tuple *, tagBLOCK *, int, int);
void __fastcall LurHoistOpconvertForOpcmp(tagLOOP *, Tuple *, Tuple *);
void __fastcall LurTryWidenComparison(tagLOOP *, Tuple *);
void __fastcall LurSetIvHashVisited(int);
void __fastcall LurClearVisited(tagLOOP *);

// @ 0x10049d40 open 84%
void __fastcall LurHoistConverts(tagLOOP *loop)
{
    if (loop->flags_4c & 1)
        return;
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        for (Tuple *t = b->field_1c->next; t != b->field_20; t = t->next) {
            if (!(t->flags & 1))
                continue;
            switch (t->opcode) {
            case 0x510:
                if (t->dst->kind == 6) {
                    Tuple *s = t->dst->src;
                    int k = s->kind;
                    if (((1 << k) & 6) || ((1 << k) & 0x60)) {
                        if (!(k == 1 && s->reg && s->reg->field_8 == k &&
                              (RegAttrib[s->reg->field_20] & 4))) {
                            Tuple *p = s->prev;
                            if (p)
                                LurHoistAddr(loop, p->prev, 0);
                        }
                    }
                }
                // fall through
            case 0x512:
                if (t->src->kind == 6) {
                    Tuple *s = t->src->src;
                    int k = s->kind;
                    if (((1 << k) & 6) || ((1 << k) & 0x60)) {
                        if (!(k == 1 && s->reg && s->reg->field_8 == k &&
                              (RegAttrib[s->reg->field_20] & 4))) {
                            Tuple *p = s->prev;
                            if (p)
                                LurHoistAddr(loop, p->prev, 0);
                        }
                    }
                }
                break;
            case 0x514:
                if (!(loop->flags_4c & 2))
                    break;
                if (t->field_2c != (int)loop->latch)
                    break;
                {
                    unsigned base = t->type.BaseType();
                    if (!((1 << base) & 0x1e))
                        break;
                    Tuple *src = t->src;
                    unsigned sbase = src->type.BaseType();
                    if (!((1 << sbase) & 0x1e))
                        break;
                    if (base != 1)
                        break;
                    if ((src->type.bits & 0x1f000) != 0x1000)
                        break;
                    unsigned short mask = 0xfff;
                    if ((t->type.bits & mask) != 8)
                        break;
                    if ((src->type.bits & mask) != 4)
                        break;
                    Tuple *dst = t->dst;
                    int k = dst->kind;
                    if (!((1 << k) & 6))
                        break;
                    if (!(dst->sym)->field_18)
                        break;
                    Tuple *found;
                    Tuple *use = Tuple::FindUse(t, &found);
                    if (use->opcode != 0x53d)
                        break;
                    Tuple *x = use->src;
                    if (x == found)
                        x = x->next;
                    int k2 = x->kind;
                    if (!((1 << k2) & 6))
                        break;
                    if (!(x->sym)->field_18)
                        break;
                    if (!LurInvariantTree(loop, x, 1))
                        break;
                    Tuple *q = t->src->prev;
                    if (!q)
                        break;
                    if (!LurFindInIvHash(q, loop->field_10, 0, 0))
                        break;
                    LurHoistOpconvertForOpcmp(loop, t, use);
                }
                break;
            }
        }
    }
    LurSetIvHashVisited(1);
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        for (Tuple *t = b->field_1c->next; t != b->field_20; t = t->next) {
            if (!(t->flags & 1))
                continue;
            unsigned op = t->opcode;
            if (op == 0x529 || op == 0x52c || op == 0x52d || op == 0x53d)
                continue;
            for (Tuple *s = t->src; s; s = s->next)
                if (s->kind == 2)
                    (s->sym)->field_a &= ~2;
        }
    }
    for (tagBLOCK *b = loop->header; b != *(tagBLOCK **)loop->latch; b = *(tagBLOCK **)b) {
        Tuple *x = b->field_20->prev;
        while ((x->flags & 1) && x->opcode == 0x52a)
            x = x->prev;
        if (x->kind == 0x11 && x->prev->opcode == 0x53d)
            LurTryWidenComparison(loop, x->prev);
    }
    LurSetIvHashVisited(0);
    LurClearVisited(loop);
    loop->field_40 = 0;
}
