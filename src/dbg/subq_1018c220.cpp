// build: /EHs-c- /GS
// @ 0x1018c220 open 87% frame: needs 4 bytes of bottom pad (frame:align=pad gives 0x144c, not 0x1444); destructor blocks are inlined instead of cold
// Emits the module's string table as subsection 0xf3 of the debug section and drops it.
// Symbol @DbgEmitStringTable@4 (dbg.obj). The writer layout is the one of the matched 0x1018c190
// (src/dbg/emitfilehashes.cpp); only the base constructor is a call here, the V7 part is inlined.
struct tagSYMBOL;
struct tagMOD;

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
struct DebugSSection {
    void Emit();
};
}

class IdScopeManager {
public:
    void Emit();
    int field_0;
};

// Stand-in: the real body is a separate function, but it has to read `this`
// or c2 drops the ecx setup at the call site.
__declspec(noinline) void IdScopeManager::Emit()
{
    field_0 = 0;
}

struct STRTAB {
    char *chars;                    // 0x00
    char field_4[0x100c];
    unsigned charsSize;             // 0x1010
};

struct tagMOD {
    char field_0[0x2c8];
    IdScopeManager *scope;                      // 0x2c8
    char field_2cc[0x1c];
    tagSYMBOL *debugSection;                    // 0x2e8
    char field_2ec[0x90];
    STRTAB *strtab;                             // 0x37c
};

extern __declspec(thread) tagMOD *tls_850;

extern "C" void __fastcall DbgEmitStringTable(tagMOD *mod)
{
    if (mod->scope)
        mod->scope->Emit();
    STRTAB *st = mod->strtab;
    if (st->charsSize == 0)
        return;
    DebugInfoClasses::V7DebugSSectionWriter writer(tls_850->debugSection);
    writer.WriteSubsection(0xf3, st->chars, st->charsSize);
    mod->strtab = 0;
}
