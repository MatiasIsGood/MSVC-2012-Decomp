// CORSIG signature element walking in lowerw.obj.
// build: ltcg /Ob1
#include "fleet/lowerw_s007.h"

int __fastcall WvmCorsigCompressedDataSize(unsigned char *p)
{
    unsigned char c = *p;
    if ((signed char)c < 0)
        return ((c & 0xc0) != 0x80) ? 4 : 2;
    return 1;
}

// @ 0x101f2bd0 exact
unsigned char *__fastcall WvmCorsigGetNextElement(unsigned char *p)
{
    int element = *p;
    bool hasOperand;
    if (element <= 0x19)
        hasOperand = (unsigned)(element - 0x11) <= 6 && element <= 0x13;
    else if (element <= 0x1c)
        hasOperand = false;
    else if (element > 0x20)
        hasOperand = false;
    else
        hasOperand = true;

    if (hasOperand) {
        ++p;
        p += WvmCorsigCompressedDataSize(p);
    } else {
        ++p;
    }
    return p;
}
