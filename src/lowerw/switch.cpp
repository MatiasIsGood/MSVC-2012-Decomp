// Switch lowering and operand-to-temporary lowering in lowerw.obj.
#include "fleet/lowerw_s007.h"

void __fastcall WvmLoSwitch(tagFUNC *func, Tuple *t, unsigned char flag);
void __fastcall WvmLowerSrcIndir(Tuple *t, Tuple *src, int flag);
void __fastcall WvmLowerSymToTmp(Tuple *t, tagSYM *sym);

// @ 0x101f3bd0 exact
void __fastcall WvmLowerSwitches(tagFUNC *func)
{
    void *cfg = *(void **)((char *)func + 8);
    void *order = *(void **)((char *)cfg + 4);
    Tuple *end = *(Tuple **)((char *)order + 0x20);
    void *first = *(void **)cfg;
    void *block = *(void **)((char *)first + 0x1c);
    Tuple *t = *(Tuple **)((char *)block + 4);
    while (t != end) {
        Tuple *next = t->next;
        if (t->opcode == 0x550)
            WvmLoSwitch(func, t, 1);
        t = next;
    }
}

// @ 0x101f3b10 forced frame align pad; cse L11#1 off; cse L11#2 off
void __fastcall WvmLowerSrcToTmp(Tuple *t, Tuple *src)
{
    unsigned char kind = src->kind;
    unsigned mask = (1u << kind) & 0x180;
    __assume(mask <= 0x180); // Keep the masked value for the branch.
    if (mask)
        return;
    if (kind == 6) {
        WvmLowerSrcIndir(t, src, 1);
        return;
    }
    mask = (1 << kind) & 0x18;
    __assume(mask <= 0x18);
    if (mask)
        return;
    WvmLowerSymToTmp(t, (tagSYM *)src->field_24);
}
