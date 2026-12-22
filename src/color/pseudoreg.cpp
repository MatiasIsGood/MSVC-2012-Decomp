// build: ltcg
// Coloring a short-lived pseudo-register directly into a free physical register.
#include "accessors.h"

CHECKED_READ(kind)

struct tagBV;
struct tagSYM;
class Tuple;

struct TupleType {
    unsigned short size : 12;
    unsigned short pad : 4;
    unsigned short hi;
};

struct tagSYM {
    char pad_0[8];
    unsigned char kind;                 // 0x08
    char pad_9[3];
    tagSYM *base;                       // 0x0c
    char pad_10[8];
    Tuple *def;                         // 0x18
    char pad_1c[4];
    unsigned long bit;                  // 0x20
    int size;                           // 0x24
    int offset;                         // 0x28
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    char pad_e[2];
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    Tuple *prev;                        // 0x18
    unsigned flags2;                    // 0x1c
    int field_20;                       // 0x20
    union {
        tagSYM *sym;                    // 0x24
        tagBV *killed;                  // 0x24
    };
    tagSYM *reg;                        // 0x28
    int field_2c;                       // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);

__declspec(noinline) Tuple *__fastcall RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next) {
        if (u->kind == 1 && u->reg == sym)
            return u;
    }
    return 0;
}

__declspec(noinline) Tuple *__fastcall RegFindInSrcList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->src; u; u = u->next) {
        if (u->kind == 1 && u->reg == sym)
            return u;
    }
    return 0;
}

// @ 0x101b6f70 open 97% regalloc: constant 0xfff hoisted into edi over the definition chain walk
int __fastcall CanColorPseudoreg(Tuple *t, tagSYM *sym, tagSYM *phys)
{
    if (RegFindInDstList(sym, t))
        return 0;

    Tuple *use = t->src;
    Tuple *def;
    Tuple *opr;
    for (tagSYM *var = use->sym; (opr = RegFindInSrcList(sym, def = var->def)) != 0; var = opr->sym) {
        if (opr->type.size != def->type.size)
            return 0;
    }

    for (Tuple *p = def->next; p != t; p = p->next) {
        if (p->flags & 1) {
            for (Tuple *s = p->src; s; s = s->next) {
                if (Read_kind(s) == 1 && s->reg->base == phys)
                    return 0;
            }
            for (Tuple *d = p->dst; d; d = d->next) {
                if (Read_kind(d) == 1) {
                    if (d->reg->base == phys)
                        return 0;
                } else if (Read_kind(d) == 0xa) {
                    if (SbvTestBit(d->killed, phys->bit))
                        return 0;
                }
            }
        }
    }

    for (opr = use; opr; opr = RegFindInSrcList(sym, def)) {
        tagSYM *var = opr->sym;
        opr->reg = RegGetSubReg(phys, opr->type.size * 8, var->offset * 8);
        def = var->def;
        Tuple *dst = RegFindInDstList(sym, def);
        dst->reg = RegGetSubReg(phys, dst->type.size * 8, dst->sym->offset * 8);
    }
    return 1;
}
