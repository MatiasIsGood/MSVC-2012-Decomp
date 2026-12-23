// Gives the CodeView frame-procedure flags for the frame pointers the local and parameter bases use.
struct BaseReg {
    char field_0[0x20];
    int number;
};
struct tagFUNC {
    char field_0[0x74];
    BaseReg *localBase;
    BaseReg *paramBase;
};
struct TLSSTATE {
    char field_0[0xdccc];
    tagFUNC *func;
};
extern __declspec(thread) TLSSTATE tls_0;
#include "accessors.h"
CHECKED_READ(func)
// @ 0x101191a0 forced 0,1,2,4,6,7,8,10,12,5,11,3,9
long MdmCvFrameProcFlags()
{
    unsigned long flags = 0;
    if (tls_0.func->localBase) {
        switch (tls_0.func->localBase->number) {
        case 5: flags = 0x4000; break;
        case 6: flags = 0x8000; break;
        default: flags = 0xc000; break;
        }
    }
    BaseReg *param = Read_func(&tls_0)->paramBase;
    if (param) {
        switch (param->number) {
        case 5: flags |= 0x10000; break;
        case 6: flags |= 0x20000; break;
        default: flags |= 0x30000; break;
        }
    }
    return flags;
}
