#include "fleet/p2dpc_s016.h"

struct HLSLCodeSegLoc {
    int file;                                   // 0
    short line;                                 // 4
    char pad_6[2];
    int offset;                                 // 8
    short seg;                                  // 0xc
    static bool __fastcall AreCodeSegsAdjacent(HLSLCodeSegLoc &a, const HLSLCodeSegLoc &b);
};

// @ 0x1022c110 open regalloc: the original keeps a in edi and b in esi; the build uses esi and edx
bool HLSLCodeSegLoc::AreCodeSegsAdjacent(HLSLCodeSegLoc &a, const HLSLCodeSegLoc &b)
{
    HLSLCodeSegLoc *pa = &a;
    const HLSLCodeSegLoc *pb = &b;
    int zero = 0, one = 1;
    (void)zero;
    // Either form of adjacency falls through to the shared update below.
    if (pb->file == pa->offset + one && pb->line == one)
        ;
    else if (pb->file == pa->offset && (short)pb->line <= (short)pa->seg + one)
        ;
    else
        return false;
    pa->offset = pb->offset;
    pa->seg = pb->seg;
    return true;
}
