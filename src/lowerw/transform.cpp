// Transformations of tuples (intrinsics, switches, field/type checks) in lowerw.obj.
#include "fleet/lowerw_s007.h"
#include <string.h>

extern "C" tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *);
extern "C" unsigned __fastcall IMetaSkipSigModifier(unsigned char *, unsigned);
extern "C" void __fastcall SymPromoteTmpvar(Tuple *);
extern "C" tagCORSIG *__fastcall IMetaCreateUniqStruct(void *, int);

// A symbol as used by the type/signature checks.
struct tagSYMBOL {
    char field_0[4];
    tagSYMBOL *field_4;
    char field_8[0x18];
    unsigned flags_20;
};

// @ 0x101f3f00 open frame: the original aligns the stack and reads a metadata module from thread-local state
void __fastcall WvmPromoteStructTemp(Tuple *t, tagCORSIG *sig)
{
    unsigned mask = 1u << t->kind;
    if (!(mask & 6) || !t->src || *(unsigned char *)((char *)t->src + 8) != 3 || *(void **)((char *)t->src + 0x18))
        return;
    SymPromoteTmpvar(t->src);
    tagSYMBOL *sym = *(tagSYMBOL **)(*(char **)((char *)t->src + 0x18) + 0xc);
    unsigned base = *(unsigned *)sig & 0xfff;
    if (!(sym->flags_20 & 0x2000000) || *(int *)((char *)sym + 0x55)) {
        sig = IMetaCreateUniqStruct(0, base);
        sym->flags_20 |= 0x2000000;
        *(tagCORSIG **)((char *)sym + 0x55) = sig;
    }
}
