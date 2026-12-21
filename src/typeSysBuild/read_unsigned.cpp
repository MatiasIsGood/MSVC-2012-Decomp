#include "type_builder.h"

// CodeView numeric leaves store small unsigned values directly in the tag.
// @ 0x10132060 forced 0,1,13,14,2,3,4,5,6,8,10,9,11,12/7; reg this esi; reg leaf ecx; reg t231 ecx
unsigned __int64 TypeSystem::TRReader::ReadUnsigned()
{
    const char *p = cursor;
    unsigned short leaf = *(const unsigned short *)p;
    if (leaf < 0x8000) {
        cursor = p + 2;
        return (int)leaf;
    }
    switch (leaf) {
    case 0x8000:
        cursor = p + 3;
        return p[2];
    case 0x8001:
        cursor = p + 4;
        return *(const short *)(p + 2);
    case 0x8002:
        cursor = p + 4;
        return (int)*(const unsigned short *)(p + 2);
    case 0x8003:
        cursor = p + 6;
        return *(const int *)(p + 2);
    case 0x8004:
        cursor = p + 6;
        return *(const unsigned *)(p + 2);
    case 0x8009:
        cursor = p + 10;
        return *(const __int64 *)(p + 2);
    case 0x800a:
        cursor = p + 10;
        return *(const unsigned __int64 *)(p + 2);
    default:
        __assume(0);
    }
}
