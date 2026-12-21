// Patching bytes in the current COFF section (coffemit.obj).
#include "coffemit.h"

extern __declspec(thread) int tls_58f0;

void __fastcall CoffUpdateChecksum(const unsigned char* pb, unsigned cb);
void __fastcall IfilePatchNbytes(char* data, unsigned a, unsigned b);

// @ 0x101b6a10 forced conv ?IfilePatchNbytes@@YIXPADII@Z dead=1,2
void __fastcall SectionPatchNbytes(char* data, unsigned a, unsigned b)
{
    if (tls_58f0)
        CoffUpdateChecksum((const unsigned char*)data, 3);
    IfilePatchNbytes(data, 3, b);
}
