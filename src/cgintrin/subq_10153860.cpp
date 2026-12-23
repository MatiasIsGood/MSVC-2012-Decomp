// @ 0x10153860 open 66% regalloc: two locals and bytes in esi:edi in the original; ours spills differently (cold XMM/float-copy layout)
// CgiGcpuMemcpyBlkMovAlignedXMMUnrollWorthIt: is an aligned memcpy block move worth unrolling
// with XMM (16-byte) moves?
#include "memory_args.h"

extern "C" int _tls_index;
extern "C" unsigned long __readfsdword(unsigned long);

struct Module {
    char field_0[0x363];
    unsigned char field_363;   // 0x363
};
struct ThreadState {
    char pad_0[0x850];
    Module *global;            // 0x850
    char pad_854[0xdd08 - 0x854];
    int forSpeed;              // 0xdd08
};
static __forceinline ThreadState *State()
{
    return (ThreadState *)((void **)__readfsdword(0x2c))[_tls_index];
}

int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple *[]);
int CgiFloatCopyCandidate(int, Tuple **, unsigned __int64);

static __forceinline int UnrollLimit()
{
    return State()->forSpeed ? 10 : 4;
}

int __fastcall CgiGcpuMemcpyBlkMovAlignedXMMUnrollWorthIt(Tuple *t, Tuple **const args, int count,
                                                          unsigned __int64 bytes, int alignment, int x)
{
    if (alignment <= x)
        alignment = x;
    unsigned __int64 transfers;
    if (alignment >= 16) {
        transfers = bytes >> 4;
    } else {
        if ((unsigned)(count - 1) > 3)
            return 0;
        if (t->intrinsic == 0x96) {
            if (((unsigned char *)t)[0x4a] || CgiFloatCopyCandidate(alignment, args, bytes))
                return 0;
        }
        if (State()->global->field_363) {
            if (((unsigned char *)t)[0x4a] || CgiFloatCopyCandidate(alignment, args, bytes))
                return 0;
        }
        if (CgiGcpuBlockIntrinBreakAlignOracle(t, args))
            alignment = 8;
        transfers = bytes / alignment;
    }
    if (transfers < (unsigned __int64)UnrollLimit())
        return 1;
    return 0;
}


