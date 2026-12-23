// Profile-guided loop unrolling: scaling a fixed-trip-count loop.
// build: /Oy
#include "pogolur.h"

// @ 0x10213640 open 77% other: with `frame align pad; reg _inner$1 eax` one instruction is missing: the original loads tls_10898 again right after storing it
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused)
{
    PogoInner1c *inner = loop->inner14->inner1c;
    if (count) {
        tls_10898 = inner->tuple->value;
        *tls_10898 /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(inner->tuple);
        tls_10898 = 0;
    }
}
