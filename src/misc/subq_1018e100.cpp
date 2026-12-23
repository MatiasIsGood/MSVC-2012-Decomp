#include "tuple.h"

struct INTRINSIC {
    __int64 flags;
    TupleType type;
    int field_c;
    int field_10;
    int field_14;
};
struct INTRINSICTYPES {
    short number;
    int field_4;
    TupleType args[8];
};
extern INTRINSIC g_102e7678[];
extern INTRINSICTYPES g_102e3028[];
extern const unsigned short g_10028858[];
extern const INTRINSIC Intrin_attrs[];
extern volatile int g_103e8180;

struct tagSYM {
    TupleType ty;            // 0
    char field_4[4];
    unsigned char kind;      // 8
    char field_9[3];
    char field_c[0xc];
    Tuple *definition;       // 0x18
    char field_1c[4];
    unsigned reg;            // 0x20
    unsigned size;           // 0x24
};

TupleType *MscGetIntrinArgType(int number);
__declspec(noreturn) void assert(const unsigned short *file, int line);
Tuple *RdrAddCvts(Tuple **src, TupleType type, Tuple **where);
void Init(TupleType *type, int kind, unsigned bits, int extra);
Tuple *ChangeLeafType(Tuple *leaf, TupleType type);

// @ 0x1018e100 open 75% regalloc: frame 0x1c vs 0x24 (the original spills nx, cur, the type and the unlink arg), this=i in ebx vs ecx and l in edi vs ebx, the loop is rotated here and the at[] clamp is an index instead of a walking pointer 75%
void __fastcall MscTypeIntrinArgs(Tuple *t)
{
    unsigned in = t->intrinNum;
    switch (in) {
    case 0xb1:
    case 0xdb:
    case 0x220:
        return;
    }
    TupleType *at = MscGetIntrinArgType(in);
    int i = 0;
    Tuple *l = t->src;
    while (l) {
        Tuple *nx = l->next;
        Tuple *def = l->sym->definition;
        if (def->opcode != 0x50d) {
            TupleType type(def->src->type);
            ChangeLeafType(def->src, type);
            Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, def->src, Tuple::InsertBefore, def);
            Tuple::Remove(def, 0);
            l = Tuple::ReplaceSrc(t, l, tmp->dst);
        }
        if (i >= 8 && (Intrin_attrs[in].flags & 0x20) != 0)
            assert(g_10028858, 0x1899);
        TupleType ty;
        if (i < 8)
            ty = at[i];
        else
            ty = at[7];
        def = l->sym->definition;
        Tuple *cur = def->src;
        if (ty.bits != (unsigned)g_103e8180 && ty.bits != cur->type.bits) {
            Tuple *where;
            Tuple::UnlinkSrc(def, cur);
            RdrAddCvts(&cur, ty, &where);
            Tuple::AppendSrc(def, cur);
            def->type = ty;
            def->dst->type = ty;
            l->type = ty;
            l->sym->ty = ty;
            l->sym->size = ty.bits & 0xfff;
        }
        i++;
        l = nx;
    }
}
