// Building a common base expression for two uses of the same induction variable.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(sym)

enum tagMEMPOOL { MP_9 = 9 };
struct tagBV { char pad_0[4]; unsigned char pool_kind; };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvAnd(tagBV *, tagBV *);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);

struct tagLOOP;
struct tagFUNC;
Tuple *__fastcall LoptBuildNewCommonBase(Tuple *, Tuple *, Tuple *);
unsigned long __fastcall LoptTranslateOpcode(Tuple *, unsigned long);
Tuple *__fastcall LoptMakeIVorRC(Tuple *, TupleType, Tuple *, unsigned long, Tuple *);
unsigned char __fastcall HshDependsOn(Tuple *, Tuple *);
Tuple *__fastcall LoptGetRegionConstantValue(Tuple *, Tuple *, tagLOOP *);
Tuple *__fastcall Tuple__Copy(Tuple *, unsigned);

#pragma pack(push, 1)
struct BaseSym {
    char pad_0[0x20];
    unsigned long field_20;
    char pad_24[0x1c];
    Tuple *field_40;
    char pad_44[0x5c - 0x44];
    void *field_5c;
};
struct BaseNode {
    BaseNode *next;                     // +0
    char pad_4[0xc - 4];
    BaseNode *field_c;
    Tuple *field_18;
    char pad_1c[0x24 - 0x1c];
    BaseSym *field_24;
    char pad_28[0x30 - 0x28];
    Tuple *field_30;
    Tuple *field_34;
};
#pragma pack(pop)

// @ 0x10158100 open 61% frame: the original reserves a 0x10-byte frame and saves ebx/esi/edi; this build needs no frame and drops most of the reconstruction
Tuple *__fastcall LoptBuildNewCommonBase(Tuple *a, Tuple *b, Tuple *extra)
{
    if (!Tuple::CmpLeafs(a, b)) {
        BaseSym *sym = (BaseSym *)Read_sym(a);
        Tuple *inner = LoptBuildNewCommonBase(a, (Tuple *)((BaseNode *)sym->field_5c)->field_c, extra);
        if (!Tuple::CmpLeafs(inner, b))
            return inner;
    }
    BaseNode *node = (BaseNode *)b->field_24;
    Tuple *delta = (Tuple *)node->field_30;
    if (delta->opcode == 0x510 && delta->src->opcode == 0x52c) {
        long long diff = (long long)((BaseSym *)((BaseNode *)delta)->field_24)->field_20
                       - (long long)((BaseSym *)Read_sym(a))->field_20;
        Tuple *constant = Tuple::MakeIntConst(a->type, diff);
        unsigned long op = LoptTranslateOpcode(a, 0x510);
        return LoptMakeIVorRC(a, a->type, constant, op, extra);
    }
    if (HshDependsOn(delta, b))
        return LoptBuildNewCommonBase(a, (Tuple *)node->field_18, extra);
    return 0;
}

Tuple *__fastcall LoptGetCommonBase(Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned long flags, tagLOOP *loop, tagFUNC *func);
