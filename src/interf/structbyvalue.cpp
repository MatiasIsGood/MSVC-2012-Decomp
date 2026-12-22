// Recognising an argument that is a structure passed by value.
#include "internal.h"

struct CheckC { char pad[4]; int field_4; };
struct CheckR { char pad[0x43]; unsigned char flags; };
struct CheckP {
    char pad[4];
    CheckR *field_4;
    char pad2[4];
    CheckC *field_c;
};
struct CheckM { char pad[0xc]; CheckP *field_c; };
struct CheckN {
    char pad[0xc];
    unsigned char byte_c;
    char pad_d[0x17];
    CheckM *field_24;
};
struct CheckF18 {
    char pad[8];
    int opcode;                             // 0x50d for the intrinsic of interest
    char pad_c[0x24];
    CheckN *field_30;
};
struct CheckSym { char pad[0x18]; CheckF18 *field_18; };

// @ 0x100d0700 forced 0,1,2,3,7,8,4,5,6
int __fastcall ItfArgIsStructurePassedByValue(Tuple *t)
{
    if (!((1u << t->kind) & 6))
        return 0;
    CheckF18 *f = ((CheckSym *)t->sym)->field_18;
    if (!f || f->opcode != 0x50d)
        return 0;
    CheckN *n = f->field_30;
    if (n->byte_c != 3)
        return 0;
    CheckP *p = n->field_24->field_c;
    if (p->field_c->field_4 && (p->field_4->flags & 1))
        return 1;
    return 0;
}
