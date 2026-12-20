// Getting the signature of a symbol source in lowerw.obj.
#include "fleet/lowerw_s007.h"

tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *sym, int flag);

struct tagSYMBOL {
    char pad0[0x20];
    unsigned flags_20;
};

struct TypeSigSym {
    char pad0[4];
    tagSYMBOL *field_4;
};

// @ 0x101b4350 forced 0,1,3,4,2; frame align pad
tagCORSIG *__fastcall WvmGetTypeSigSymSrc(Tuple *t)
{
    TypeSigSym *sym = (TypeSigSym *)t->field_24;
    tagSYMBOL *mod = sym->field_4;
    if (!mod || !(mod->flags_20 & 0x2000000))
        return 0;
    return ModGetCorSig(mod, 0);
}
