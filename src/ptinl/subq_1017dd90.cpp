// @ 0x1017dd90 open 92% layout: profile-arranged blocks; one extra 4-byte spill slot in the original (frame 0x18 vs 0x14, align pad adds nothing), _sym/_m registers differ 92%
// PtInlRedefdTree from ptinl.obj: does the expression tree t redefine anything in the
// definition bit vector defs? 2005 reference ptinl.c, with the 2012 field offsets
// (Tuple from tuple.h, tagSYM as in src/ptinl/motion.cpp) and the added kind 0x12.
#include "tuple.h"

struct tagBV;
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                         // 0x08
    char field_9[3];
    tagSYM *equiv;                              // 0x0c
    tagSYM *nextEquiv;                          // 0x10
    int field_14;
    Tuple *definition;                          // 0x18
    int field_1c;
    unsigned long key;                          // 0x20
    long size;                                  // 0x24
    long offset;                                // 0x28
};

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return other == sym || (other->offset < sym->offset + sym->size &&
                            sym->offset < other->offset + other->size);
}

int __fastcall PtInlRedefdTree(Tuple *t, tagBV *defs)
{
    if (t->kind == 0xe || t->kind == 0x12)
        return 1;
    for (Tuple *l = t->src; l != 0; l = l->next) {
        if (((1 << l->kind) & 6) != 0 && l->sym->definition != 0) {
            if (PtInlRedefdTree(l->sym->definition, defs) != 0)
                return 1;
            continue;
        }
        switch (l->kind) {
        case 1: {                              // a register
            tagSYM *reg = l->reg;
            if (reg != 0 && reg->kind == 1)
                return 1;
            break;
            }
        case 2: {                              // a symbol
            tagSYM *s = l->sym;
            if (s->kind != 5 && s->kind != 3 && s->kind != 4 && s->kind != 6 &&
                SbvTestBit(defs, -2))          // PTINL_MEMKEY
                return 1;
            for (tagSYM *m = s->equiv; m != 0; m = m->nextEquiv)
                if (Overlap(s, m) && SbvTestBit(defs, m->key))
                    return 1;
            break;
            }
        case 5:
        case 6: {                              // memory operands
            tagSBVNEXTPOS it;
            if (SbvTestBit(defs, -2))          // PTINL_MEMKEY
                return 1;
            for (unsigned q = SbvNextEx((tagBV *)t->parameters, &it); q != (unsigned)-1; q = SbvNextEx(0, &it))
                for (tagSYM *m = SymKeyToSym(q); m != 0; m = m->nextEquiv)
                    if (SbvTestBit(defs, m->key))
                        return 1;
            break;
            }
        }
    }
    return 0;
}
