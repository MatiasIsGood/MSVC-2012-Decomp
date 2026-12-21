// RPC (remote procedure call) candidate detection in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

struct RpcSym {
    unsigned bits_0;
    char field_4[4];
    unsigned char byte_8;
    char field_9;
    char field_a[0xc - 0xa];
    void *field_c;
    char field_10[0x18 - 0x10];
    void *field_18;
    char field_1c[0x20 - 0x1c];
    unsigned index_20;
};

int WvmSymIsRPCandidate(tagSYM *sym, unsigned long *out);

// @ 0x101f8810 exact
int WvmSymIsRPCandidate(tagSYM *sym, unsigned long *out)
{
    RpcSym *s = (RpcSym *)sym;
    unsigned kind = (s->bits_0 >> 12) & 0x1f;
    if (((1u << kind) & 0x1e) == 0)
        return 0;
    if (s->byte_8 != 3 || s->field_18 != 0) {
        RpcSym *p = (RpcSym *)s->field_c;
        if (*(int *)((char *)p + 4) != 0) {
            unsigned char b = p->byte_8;
            if ((b != 3 && b != 4 && b != 5 && b != 6) || (p->field_9 & 2))
                return 0;
        }
    }
    if (out)
        *out = s->index_20;
    return 1;
}

// @ 0x101f8870 exact
int WvmTupIsRPCandidate(Tuple *t, unsigned long *out)
{
    unsigned char op = *(unsigned char *)((char *)t + 0xc);
    RpcSym *x;
    if (!((((1u << op) & 6) && (x = *(RpcSym **)((char *)t + 0x24))->byte_8 == 3 && x->field_18 == 0) ||
          ((op == 2 || op == 1) && *(int *)((char *)(x = *(RpcSym **)((char *)t + 0x24))->field_c + 4) != 0)))
        return 0;
    return WvmSymIsRPCandidate((tagSYM *)x, out);
}
