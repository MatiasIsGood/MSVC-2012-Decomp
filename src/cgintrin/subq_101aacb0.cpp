// Lowering the block-intrinsic loop form: per intrinsic number, build the loop tuples.
#include "tuple.h"

struct ThreadState { char pad[0x123f4]; int field_123f4; };
extern __declspec(thread) ThreadState tls_0;

long long __cdecl allmul(long long, long long);
unsigned long long __cdecl aulldvrm(unsigned long long, unsigned long long);
int __fastcall CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple **);

// @ 0x101aacb0 open 4% partial: only the 0x96/0x97 switch arms head is decoded; the intrinsic loop lowering body is not reconstructed
Tuple *__fastcall CgiLoopForBlockIntrin(Tuple *t, Tuple **const p)
{
    Tuple *result = 0;

    switch (t->intrinNum) {
    case 0x96:
        break;
    case 0x97: {
        Tuple *a = p[1];
        Tuple *b = p[2];
        long long n = (long long)(int)(short)t->field_40 * (long long)b->field_2c;
        if (CgiGcpuBlockIntrinBreakAlignOracle(t, p)) {
            unsigned long long q = aulldvrm((unsigned long long)n, 8);
            result = (Tuple *)q;
        }
        break;
    }
    default:
        break;
    }
    return result;
}
