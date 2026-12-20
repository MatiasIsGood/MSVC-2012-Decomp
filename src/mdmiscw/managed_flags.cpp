#include "managed.h"

// @ 0x10095970 forced 0,4,5,1,2/3; reg t240 edx; reg t241 ecx; reg options eax; reg sym esi; speed off
void WvmInitFuncFlags(tagSYMBOL *sym)
{
    WvmOptions *options = tls_850;
    if (options->mode & 2) {
        tls_123f4.managed = 1;
        tls_123f4.field_4 = 1;
        tls_123f4.native = 0;
        tls_123f4.field_10 = 0;
        tls_123f4.field_14 = 0;
        tls_123f4.field_18 = 0;
        tls_123f4.field_20 = 0;
        tls_123f4.field_24 = 0;
        tls_123f4.field_1c = 0;
        if (!(options->mode & 1) && (sym->typeFlags & 0x100000)) {
            tls_123f4.managed = 0;
            tls_123f4.field_4 = 0;
            tls_123f4.native = 1;
        }
    } else {
        tls_123f4.managed = 0;
        tls_123f4.native = 0;
    }
}

// @ 0x101aeac0 forced 0,2,4,6,9,11,13,1,3,5,10,12/7,8
int WvmGetUnsupportedMSIL(tagFUNC *func)
{
    int unsupported = 0;
    if (func->flags & 0x800)
        unsupported |= 0x200;
    if (func->flags & 0x40)
        unsupported |= 8;
    if (func->flags2 & 0x8000)
        unsupported |= 0x8000;
    if (!func->symbol->field_9e) {
        unsigned managed = (func->symbol->typeFlags >> 10) & 1;
        __assume(func->symbol != 0);
        if (!managed)
            unsupported |= 0x20;
    }
    if (tls_123f4.field_18)
        unsupported |= 1;
    if (tls_123f4.field_20)
        unsupported |= 0x20000;
    return unsupported;
}
