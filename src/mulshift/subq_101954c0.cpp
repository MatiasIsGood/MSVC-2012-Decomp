// @ 0x101954c0 open 8% partial: only the entry is reconstructed (the small-divisor fast path returning &g_100016b0[d-3] - 16-byte umag64 entries - and the clear of the thread state's 0xf638 cache flag, reached with __readfsdword(0x2c)); the 64-bit Granlund-Montgomery magic computation (aullrem/aulldiv/allmul on the divisor, the correction loop with the 0x3f shift counter, and the writes of magic/shift to TLS 0xf630/0xf63c) is not reconstructed - there is no 2005/2008 reference for this function
#include <intrin.h>

// Magic number for an unsigned 64-bit division: 16 bytes each.
struct umag64 {
    unsigned __int64 magic;         // 0
    int shift;                      // 8
    int field_c;                    // 0xc
};
extern umag64 g_100016b0[];          // precomputed magics, indexed by divisor - 3

// Thread state fields this function uses, at the offsets the original code shows.
struct ThreadState {
    char pad_0[0xf630];
    unsigned __int64 magic;         // 0xf630
    int field_f638;                 // 0xf638
    int field_f63c;                 // 0xf63c
};
extern "C" unsigned long _tls_index;

// The magic multiplier and shift for dividing by d (Granlund-Montgomery); the
// last result is cached in the thread state.
umag64 *__fastcall MsGetUnsignedMagic64(unsigned __int64 d)
{
    unsigned lo = (unsigned)d, hi = (unsigned)(d >> 32);
    if ((__int64)(d - 3) <= 9)
        return &g_100016b0[lo - 3];
    ThreadState *tls = *(ThreadState **)((char *)__readfsdword(0x2c) + _tls_index * 4);
    tls->field_f638 = 0;
    (void)hi;
}
