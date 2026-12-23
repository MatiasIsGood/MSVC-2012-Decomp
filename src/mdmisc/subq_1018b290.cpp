// @ 0x1018b290 open 83% other: switch skeleton and the two register-fix helpers reconstructed from the listing; the common handler duplicates code (496 vs 413 hot bytes) and the cold cases 0x2f3/0x2fb are not reconstructed
// MdmAvoidRetypeFaults: before a register's type is retyped, make sure the previous
// instructions cannot read that register with the old type.
#include "tuple.h"

struct tagFLOWGRAPH;
struct tagBLOCK;

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;   // 8
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;          // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *entry;       // 0
};

struct tagSYM {
    char field_0[0xc];
    int field_c;           // 0xc
    char field_10[0x10];
    int field_20;          // 0x20
};

extern TupleType g_103fa818;
extern TupleType g_103fa820;

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int, TupleType);
Tuple *MakePhysReg(int, TupleType);
Tuple *MakeBinary(unsigned, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
void InsertBefore(Tuple *, Tuple *);

static __forceinline void FixSrcReg(Tuple *t)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1)
        return;
    if ((dst->type.bits & 0x1f000) != 0x5000)
        return;
    tagSYM *dreg = (tagSYM *)dst->field_28;
    Tuple *p = t->prev;
    if (!p)
        return;
    int count = 0;
    while (p) {
        if (p->kind == 0x19 || p->kind == 0x1a)
            return;
        Tuple *s = 0;
        if (p->flags & TUPLE_IS_INSTR) {
            s = p->src;
            if (!s) {
                if (count++) {
                    p = p->prev;
                    continue;
                }
                s = p->dst;
            }
        } else {
            p = p->prev;
            continue;
        }
        while (s) {
            if (s->kind == 1) {
                tagSYM *sreg = (tagSYM *)s->field_28;
                if (sreg->field_c == dreg->field_c && sreg->field_20 == dreg->field_20)
                    return;
                if (s->type.bits == g_103fa818.bits)
                    return;
                Tuple *phys = MakePhysReg(sreg->field_20, g_103fa818);
                MakeBinary(0x2b7, g_103fa818, phys, t, phys, InsertBefore, t);
                return;
            }
            s = s->next;
        }
        p = p->prev;
    }
}

static __forceinline void FixXmmSrc(Tuple *t)
{
    if ((t->type.bits & 0x1f000) != 0x5000)
        return;
    Tuple *src = t->src;
    if (src->kind != 1)
        return;
    tagSYM *reg = (tagSYM *)src->field_28;
    if (reg->field_20 < 0x90 || reg->field_20 > 0x15f)
        return;
    unsigned size = src->type.bits & 0xfff;
    if (size >= 0x10)
        return;
    TupleType ty = size == 8 ? g_103fa820 : g_103fa818;
    tagSYM *xmm = MscGetCorrespondingXMMRegister(reg, 0, ty);
    Tuple *phys = MakePhysReg(xmm->field_20, ty);
    Tuple::ReplaceSrc(t, src, phys);
}

void __fastcall MdmAvoidRetypeFaults(tagFUNC *func)
{
    Tuple *t = func->graph->entry->first;
    while (t) {
        switch (t->opcode) {
        case 0x5a: case 0x5b: case 0x5e: case 0x62:
        case 0x201: case 0x218: case 0x294: case 0x295: case 0x3d3:
        case 0x2f4: case 0x2f7:
            FixSrcReg(t);
            break;
        case 0x3d7: case 0x3d8:
            FixXmmSrc(t);
            break;
        case 0x67:
            continue;
        default:
            break;
        }
        t = t->next;
    }
}




