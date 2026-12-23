// LurIsLinearAddress: decide whether a tuple's address is a linear expression of the loop.

#include "lur.h"
#include "accessors.h"

CHECKED_READ(prev)

extern int NoCodeGenPass;

struct LIIndirSym {
    char pad_0[8];
    unsigned char byte_8;
    unsigned char flags_9;
    unsigned char flags_a;
    char pad_b;
    struct LIIndirInfo *info_c;
    char pad_10[0x44 - 0x10];
    unsigned char flags_44;
};
struct LIIndirInfo { char pad_0[0x10]; int field_10; };
struct LILoop { char pad_0[0x40]; int field_40; };

extern __declspec(thread) int tls_efc8;

int __fastcall LurAddressExpressionIsLinear(tagLOOP *loop, Tuple *t, int *out);

// layout: the build's prologue keeps edx where the original keeps ecx, the TLS state is read with fs:[0] instead of fs:[0x2c], and the profiled compiler moved the NoCodeGenPass and byte_8 dispatch blocks to a cold area.
// @ 0x100889c0 open 73% layout: the prologue register and TLS form differ, and the dispatch blocks are cold
int __fastcall LurIsLinearAddress(tagLOOP *loop, Tuple *t)
{
    if (((LILoop *)loop)->field_40 == 0)
        return 0;
    tls_efc8 = 0;
    Tuple *base = t->src;
    unsigned char kind = base->kind;
    int offset = 0;
    if (NoCodeGenPass) {
        if (kind == 1)
            return 1;
        if (kind == 2 && ((LIIndirSym *)base->sym)->flags_44 & 4)
            return 1;
        return 0;
    }
    if (kind == 1) {
        if (!Read_prev(base) || !Read_prev(Read_prev(base)))
            return 0;
        if (!LurAddressExpressionIsLinear(loop, Read_prev(Read_prev(base)), &offset))
            return 0;
        if (tls_efc8 == 0)
            return 0;
        if ((unsigned short)t->type.bits != (unsigned short)offset)
            return 0;
        return offset == (int)(long)Read_prev(base);
    }
    if (kind == 2) {
        LIIndirSym *s = (LIIndirSym *)base->sym;
        if (s->info_c->field_10 != 0)
            return 0;
        unsigned char b = s->byte_8;
        if (b == 4) {
            if (!(s->flags_9 & 2) || !(s->flags_a & 0x80))
                return 1;
            return 0;
        }
        if (b == 3 || b == 5 || b == 6)
            return 0;
    }
    return 0;
}
