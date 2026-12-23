// Lowering a divide or remainder by a power of two into shifts and masks.
#include "tuple.h"

struct ThreadState {
    char pad_0[0xdcf4];
    int optimizing;              // 0xdcf4
};
extern __declspec(thread) ThreadState tls_0;

// @ 0x1014d5f0 open 0% partial: entry guard only; the power-of-two divide/remainder lowering is not reconstructed
Tuple *__fastcall LoDivOrRemByPow2(Tuple *t)
{
    if (tls_0.optimizing != 0) {
        // the pass body is not reconstructed
    }
    return 0;
}
