// @ 0x100cf840 open 77%
// Whole-program alias analysis: whether an intrinsic call has no aliasing results.
// WpaTupIsNoAliasIntrinsicCall(Tuple *, int) from wpabu.obj. The 2005 source has the
// same chain as gotos; here it is the equivalent switch.
#include "pool.h"

class Tuple {
public:
    unsigned char pad_c[0xc];
    unsigned char kind;                     // 0xc
    unsigned char pad_48[0x48 - 0xd];
    unsigned short word_48;                 // 0x48
};

int WpaBUInstrHasNoAlivePtrResults(Tuple *t);
int __fastcall WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int pos);

extern __declspec(thread) int tls_123f4;    // Wvm_flag

int __fastcall WpaTupIsNoAliasIntrinsicCall(Tuple *t, int pos)
{
    if (t->kind != 0x12)                    // TK_INTRINSIC
        return 0;
    switch (t->word_48) {
    case 0xa3: case 0xa4: case 0xa6: case 0xac: case 0xad:
    case 0x34b: case 0x34c: case 0x34e: case 0x35b:
        if (pos != 1)
            return 1;
        if (!WpaBUInstrHasNoAlivePtrResults(t))
            return 0;
        return 1;
    case 0xa5: case 0xa7: case 0xaa: case 0x34d: case 0x34f:
        return 1;
    default:
        if (!tls_123f4)
            return 0;
        if (WpaTupIsWvmNoAliasIntrinsicCall(t, pos))
            return 1;
        return 0;
    }
}
