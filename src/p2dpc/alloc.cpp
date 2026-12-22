// build: ltcg /EHs-c-
char *__fastcall getmem(unsigned pool, unsigned size);

struct CFInfoBase { char pad[0x30]; };

namespace DPCCodeEmitter {
    struct CFInfo : CFInfoBase {
        CFInfo();
        static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}

namespace PointsToAnalysis {
    union AddrOf {
        AddrOf();
        char pad[8];
        static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}

template <int N, class T>
T *__fastcall AllocateArray(unsigned n)
{
    return new T[n];
}

// @ 0x10226940 forced 0,1,3,2; counts entry=1 fill; speed off
template PointsToAnalysis::AddrOf *__fastcall AllocateArray<8, PointsToAnalysis::AddrOf>(unsigned);

// Keep a second element type in the same LTCG link so ??_H stays out-of-line with a variable stride and ctor.
template DPCCodeEmitter::CFInfo *__fastcall AllocateArray<8, DPCCodeEmitter::CFInfo>(unsigned);
