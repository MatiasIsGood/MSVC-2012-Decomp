#include "lur.h"

extern __declspec(thread) int tls_ef8c;
extern __declspec(thread) int tls_1073c;

// The unrolling state a loop carries in its tagLUR.
struct PeelState {
    char field_0[0x18];
    int count_18;
    char field_1c[0xc];
    int field_28;
};

// @ 0x101ab860 open 62% layout: sharing the enabled test restores both TLS loads; the fallback becomes neg/sbb/and instead of a second test and a branch to return 3
int __fastcall LurDeterminePeel(tagLOOP *loop)
{
    int enabled = tls_ef8c;
    if (enabled && tls_1073c == 2) {
        PeelState *s = (PeelState *)loop->lur;
        int n = s->count_18;
        if (n > 6 && (s->field_28 > 0x1c || n >= 12))
            return 0;
        return n;
    }
    return enabled ? 3 : 0;
}
