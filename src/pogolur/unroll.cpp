// Profile-guided loop unrolling: scaling a fixed-trip-count loop.
// build: /Oy
#include "pogolur.h"

// @ 0x10213640 forced frame align pad; reg _inner$1 eax
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused)
{
    PogoInner1c *inner = loop->inner14->inner1c;
    if (count) {
        // Keep the tuple value in a register until the store, then reread the pointer from TLS.
        __int64 *value = inner->tuple->value;
        __assume(value != 0);
        tls_10898 = value;
        __int64 *volatile &slot = tls_10898;
        *slot /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(inner->tuple);
        tls_10898 = 0;
    }
}
