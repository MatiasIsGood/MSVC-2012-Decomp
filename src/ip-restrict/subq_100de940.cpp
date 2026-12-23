// ChangeAddrSrcToSymSrc: replace an address source operand by a symbol source (ip-restrict.obj).
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYM {
    int field_0;              // 0x00
    struct tagSYM *field_4;   // 0x04
    unsigned char field_8;    // 0x08
    unsigned char field_9;
    unsigned char field_a;    // 0x0a
    unsigned char field_b;    // 0x0b
    tagSYM *field_c;          // 0x0c
    tagSYM *field_10;         // 0x10
    char field_14[8];
    int field_1c;             // 0x1c
    char field_20[4];
    unsigned short field_24;  // 0x24
    char field_26[0x12];
    tagSYM *field_38;         // 0x38
    int field_3b;             // 0x3b
    unsigned char field_3f;   // 0x3f
    Tuple *field_40;          // 0x40
};

struct tagSYMAUX {
    char field_0[0x40];
    unsigned char field_40;   // 0x40
};
#pragma pack(pop)

// The 4-byte local whose Init is called before the type bits are merged into the tuple.
struct tagTYPETMP {
    int field_0;
    void __fastcall Init(int, int, int);
};

tagSYM *__fastcall newsym(int, int);
int __fastcall newkey();
void __fastcall SSSetKey(tagSYM *, int);
Tuple *__fastcall SymMakeUserVar(tagSYM *);
Tuple *__fastcall MakeSym(unsigned long op, TupleType type, Tuple *t);
void __fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);

namespace InterProceduralRestrictAnalysis {
// @ 0x100de940 open 88% regalloc: frame 0x8 vs 0x14, p kept in edi instead of ebx, the Init local is not a
// named class here
void __fastcall ChangeAddrSrcToSymSrc(Tuple *t)
{
    Tuple *p = t->src;
    while (p) {
        Tuple *next = p->next;
        if (p->kind == 3) {
            tagSYM *sym = (tagSYM *)p->sym;
            if (sym != 0 && sym->field_c == sym && sym->field_4 != 0 && sym->field_8 == 4
                && (((tagSYMAUX *)sym->field_4)->field_40 & 1) == 0) {
                tagSYM *var = sym->field_38;
                if (var == 0) {
                    tagSYM *q;
                    for (q = sym; q != 0; q = q->field_10)
                        q->field_a |= 0x80;
                    var = newsym(1, 0);
                    sym->field_38 = var;
                    SSSetKey(var, newkey());
                    var->field_3b = (var->field_3b & ~0x1c) | 3;
                    var->field_3f = (var->field_3f & ~0xc) | 2;
                    var->field_1c = 8;
                }
                Tuple *userVar = SymMakeUserVar(var);
                tagTYPETMP tmp;
                tmp.Init(2, userVar->field_24, userVar->field_24);
                userVar->field_40 = (int)sym;
                int bits = (int)userVar->vtable ^ tmp.field_0;
                bits &= 0x1ffff;
                userVar->vtable = (void *)((int)userVar->vtable ^ bits);
                int op = userVar->opcode;
                *(unsigned char *)((char *)userVar + 0xb) |= 0x20;
                TupleType type;
                type.bits = *(unsigned *)&userVar->vtable;
                Tuple *leaf = MakeSym(0x4fc, type, userVar);
                ReplaceSrc(t, p, leaf);
            }
        }
        p = next;
    }
}
} // namespace InterProceduralRestrictAnalysis
