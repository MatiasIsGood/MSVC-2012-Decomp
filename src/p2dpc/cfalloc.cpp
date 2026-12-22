// build: ltcg /EHs-c-
char *__fastcall getmem(unsigned pool, unsigned size);

struct CFInfoBase { char pad[0x30]; };

namespace DPCCodeEmitter {
    struct CFInfo : CFInfoBase {
        CFInfo();
        static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}

template <int N, class T>
T *__fastcall AllocateArray(unsigned n)
{
    return new T[n];
}

// @ 0x10226980 forced 0,1,3,2; counts entry=1 fill; speed off
template DPCCodeEmitter::CFInfo *__fastcall AllocateArray<8, DPCCodeEmitter::CFInfo>(unsigned);

// The iterator also constructs eight-byte elements, so neither the stride
// nor the constructor address is constant across the whole link.
namespace PointsToAnalysis {
    union AddrOf {
        AddrOf();
        char pad[8];
        static __forceinline void *__cdecl operator new[](unsigned n) { return getmem(8, n); }
    };
}
// @ 0x10226940 forced 0,1,3,2; counts entry=1 fill; speed off
template PointsToAnalysis::AddrOf *__fastcall AllocateArray<8, PointsToAnalysis::AddrOf>(unsigned);
