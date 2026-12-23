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


