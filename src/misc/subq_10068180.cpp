// @ 0x10068180 open 58% partial: the dispatch and the symbol/size walk are reconstructed, the exact constant-size checks and the YMM copy paths are not
// MscIsFloatOrVectorConstant from misc.obj: is the tuple a float or vector constant, and of what
// size; on success the constant's bytes are copied to out. The main path is not reconstructed.
#include "tuple.h"
#include <string.h>

union tagYMMVALTYPE;

extern unsigned g_103e7370;
extern unsigned g_103e736c;
extern unsigned g_103e7368;

struct tagSYMCHAIN;
struct tagSYM {
    char field_0[0xc];
    tagSYMCHAIN *field_c;                       // 0xc
    char field_10[0x18];
    unsigned long field_28;                     // 0x28
};
struct tagSYMCHAIN {
    char field_0[4];
    tagSYM *field_4;                            // 4
};

void *__fastcall MscFindFloatValue(tagSYM *sym, unsigned size, unsigned long off);
int __fastcall MscIsXmmConst(Tuple *t, void *buf);
int __fastcall MscGetMaximumVectorSize(int);

int __fastcall MscIsFloatOrVectorConstant(Tuple *t, tagYMMVALTYPE *out)
{
    unsigned type = t->type.bits;
    unsigned base = (type >> 12) & 0x1f;
    unsigned size = type & 0xfff;
    unsigned maxsize = 0x10;

    if (base != 5 && type != g_103e7370 && type != g_103e736c && type != g_103e7368
        && base != 0xc && base != 0xd && base != 0xe)
        return 0;
    if (size > maxsize)
        return 0;
    if (((1 << t->kind) & 6) == 0)
        return 0;
    tagSYM *sym = t->sym;
    if (!sym)
        return 0;
    tagSYM *chain = sym->field_c->field_4;
    if (!chain)
        return 0;
    if (size == 8) {
        if (MscFindFloatValue(chain, size, sym->field_28) != 0)
            return 0;
    }
    unsigned count = (unsigned)chain->field_28;
    if ((int)count < (int)maxsize)
        return 0;
    if (count % maxsize != 0)
        return 0;
    if ((int)count > MscGetMaximumVectorSize(1))
        return 0;
    char buf[0x30];
    if (count != maxsize) {
        if (!MscIsXmmConst(t, buf))
            return 0;
    } else {
        if (!MscIsXmmConst(t, buf))
            return 0;
    }
    if (out) {
        memcpy(out, buf, count);
        return (int)count;
    }
    return (int)count;
}
