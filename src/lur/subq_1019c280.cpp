// Rewrites a shift of an induction variable into a rotate when the shift
// count is a constant the loop unroller can prove (lur.obj).
#include "lur.h"

struct tagSYM {
    char field_0[0x20];
    unsigned long number;         // 0x20
};
struct SsaRegister {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x18];
    unsigned long number;           // 0x20
};

extern "C" int g_103e7fc4;

unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall Init(TupleType *, int, int, int);
int __fastcall LurIsIvInstr(Tuple *, int);
Tuple *__fastcall LurTryStrengthChangeVar(tagLOOP *, Tuple *, TupleType, int);
void __fastcall LurInsertTreeForSrc(Tuple *, Tuple *);
void __fastcall SduRemoveTree(Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, int, int, Tuple *);
bool __fastcall EquivType(TupleType *, TupleType *);
bool __fastcall IsCompatibleWith(TupleType *, TupleType *);
Tuple *__fastcall ChangeLeafType(Tuple *, TupleType);
Tuple *__fastcall FindUse(Tuple *, Tuple **);
Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall RemoveSrc(Tuple *, Tuple *);
void __fastcall set_ssa_DefNo(SsaRegister *, unsigned);

static __forceinline int KindIn(Tuple *t, int set)
{
    int mask = 1 << t->kind;
    mask &= set;
    __assume(mask >= 0);
    return mask;
}

// @ 0x1019c280 open 14% partial: first KindIn/reg checks and the Init/LurIsIvInstr/LurTryStrengthReduceVar calls only; the rest of the shift-to-rotate decision tree is not reconstructed
void __fastcall LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t)
{
    Tuple *src = t->src;
    TupleType type;
    int size;
    Tuple *iv;

    if (!KindIn(src, 6) && !KindIn(src, 0x60))
        return;
    if (src->kind == 1 && src->reg && (g_10001a40[src->reg->number * 4] & 4))
        return;
    if (src->prev == 0)
        return;
    size = t->type.bits & 0xfff;
    iv = src->prev->prev;
    Init(&type, 2, size, size);
    if (size == 4) {
        if (!LurIsIvInstr(iv, 4))
            return;
        iv = LurTryStrengthChangeVar(loop, iv, type, 3);
    } else if (size == 8) {
        if (!LurIsIvInstr(iv, 3))
            return;
        iv = LurTryStrengthChangeVar(loop, iv, type, 3);
    } else {
        return;
    }
    if (!iv)
        return;
    if (!EquivType(&iv->type, &t->type))
        return;
}


