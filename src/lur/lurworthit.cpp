#include "lur.h"

struct tagFUNC { char pad[0xc]; int field_c; };
struct C2State { char pad[0x394]; int flags; };

struct C2State;
struct LurState {
    int field_ef7c, field_ef80, field_ef84, field_ef88, field_ef8c, field_ef90, field_ef94, field_ef98;
    int field_ef9c, field_efa0, field_efa4, field_efa8, field_efac, field_efb0, field_efb4;
};
struct ThreadState {
    char field_0[0x850];
    C2State *module;
    char field_854[0xef7c - 0x854];
    LurState lur;
    char field_efb8[0x1073c - 0xefb8];
    int field_1073c;
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x1009b6f0 forced 0,2,3,5,6,7,4,1
int __fastcall LurWorthIt(tagFUNC *func)
{
    if (tls_0.module->flags & 0x40000000)
        return 0;
    if (tls_0.field_1073c == 1)
        return 0;
    if (func->field_c) {
        tls_0.lur.field_ef7c = 0;
        tls_0.lur.field_ef80 = 0;
        tls_0.lur.field_ef84 = 0;
        tls_0.lur.field_ef88 = 0;
        tls_0.lur.field_efa4 = 1;
        tls_0.lur.field_efac = 1;
        tls_0.lur.field_ef98 = 1;
        tls_0.lur.field_ef90 = 0;
        tls_0.lur.field_efa0 = 0;
        tls_0.lur.field_ef94 = 0;
        tls_0.lur.field_efb0 = 1;
        tls_0.lur.field_efa8 = 1;
        tls_0.lur.field_ef8c = 0;
        tls_0.lur.field_efb4 = 1;
        return 1;
    }
    return 0;
}
