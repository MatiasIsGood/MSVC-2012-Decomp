// Profile-guided loop unrolling: scaling a fixed-trip-count loop.
// build: /Oy
#include "pogolur.h"

// The scale just stored is read back from the thread's block.
static __forceinline __int64 *LoopScale() { __int64 *scale = tls_10898; __assume(scale != 0); return scale; }

// @ 0x10213640 open regalloc: the original saves ecx and uses ebx for the loop; the build makes a frame pointer or uses ebp
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused)
{
    PogoInner1c *inner = loop->inner14->inner1c;
    if (count) {
        tls_10898 = inner->tuple->value;
        *LoopScale() /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(inner->tuple);
        tls_10898 = 0;
    }
}
