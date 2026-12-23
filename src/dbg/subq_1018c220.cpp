// build: /EHs-c- /GS
// DbgEmitStringTable: writes the string table as subsection 0xf3 of the debug section.
struct tagSYMBOL;
struct tagMOD;
struct initil;

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;
    }
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
    __forceinline ~Buffer() {}
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    __forceinline ~Array() {}
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;

namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
};
struct DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    CPPCollectionClasses::Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
    DebugSSectionWriter(tagSYMBOL *);
    __forceinline ~DebugSSectionWriter() {}
};
class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    V7DebugSSectionWriter *next;
    int field_1434, field_1438;
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void WriteSubsection(int, const void *, unsigned);
};
}

class IdScopeManager {
public:
    void Emit();
};

typedef CPPCollectionClasses::Array<char, 4096, PoolAlloc0> DebugStrings;

struct DebugState {
    char field_0[0x2c8];
    IdScopeManager *scope;    // 0x2c8
    char field_2cc[0x1c];
    tagSYMBOL *debugSection;   // 0x2e8
    char field_2ec[0x90];
    DebugStrings *strings;    // 0x37c
};
extern __declspec(thread) DebugState *tls_850;

// @ 0x1018c220 open 87%
extern "C" void __fastcall DbgEmitStringTable(DebugState *state)
{
    if (state->scope)
        state->scope->Emit();
    DebugStrings *strings = state->strings;
    if (!strings->count)
        return;
    DebugInfoClasses::V7DebugSSectionWriter writer(tls_850->debugSection);
    writer.WriteSubsection(0xf3, strings->data, strings->count);
    state->strings = 0;
}
