// build: ltcg /Ob1 /EHs-c-
// Deleting destructor of V7DebugSSectionWriter (dbg.obj).
#include "buffer.h"

struct tagSYMBOL;

namespace DebugInfoClasses {
using CPPCollectionClasses::Buffer;

template<int N>
class SymbolBuffer : public Buffer<N, PoolAlloc0> {
public:
    unsigned count;
};

struct DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
public:
    __forceinline ~V7DebugSSectionWriter()
    {
        if (relocations.ownsBuffer && relocations.data)
            ((PooledMemoryAllocatorFreelist *)relocations.data)[-1].used = 0;
        if (bytes.ownsBuffer && bytes.data)
            ((PooledMemoryAllocatorFreelist *)bytes.data)[-1].used = 0;
    }
    static void operator delete(void *) {}
};

// @ 0x101b2dc0 forced 0,3,6/1,2,4,5
void DeleteV7DebugSSectionWriter(V7DebugSSectionWriter *writer)
{
    delete writer;
}
}
