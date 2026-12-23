// @ 0x1011a110 open 87% regalloc: CV_LineSection header + empty file block; layout and calls match, only the zero-value register choice (ecx/eax/ebx) and one AppendDWord inlining differ
// DebugSLines::InitLineNumbersForCon: fills the CV_LineSection header and starts an
// empty file block.
struct tagSYMBOL;

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    void Append(const void *, unsigned, void **);
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    void Append(const T &item);
    void Append(const T items[], unsigned n);
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;

namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};
class DebugSSubsection {
public:
    int kind;                                  // +0
    SymbolBuffer<1024> bytes;                  // +4
    char pad[0x41c - 4 - sizeof(SymbolBuffer<1024>)];
    unsigned long field_420;                   // +0x420
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};
class DebugSLines {
public:
    void *vtable;                              // +0
    DebugSSubsection sub;                      // +4
    char pad[0x52c - 4 - sizeof(DebugSSubsection)];
    unsigned long field_52c;                   // +0x52c
    unsigned long field_530;                   // +0x530
    unsigned long field_534;                   // +0x534
    unsigned long field_538;                   // +0x538
protected:
    void InitLineNumbersForCon(tagSYMBOL *, int, int, unsigned long);
    void ResetFileBlock(unsigned long);
};
}

extern __declspec(thread) int tls_123f4;

namespace DebugInfoClasses {
void DebugSLines::InitLineNumbersForCon(tagSYMBOL *symbol, int a2, int a3, unsigned long a4)
{
    sub.bytes.length = 0;
    sub.bytes.count = 0;
    sub.field_420 = 0;
    field_52c = 0;
    field_530 = 0;
    field_534 = 0;
    field_538 = a3;
    sub.GenerateReloc(0, symbol, 0);
    sub.bytes.AppendWord(0);
    sub.bytes.AppendWord(0);
    if (!tls_123f4) {
        sub.bytes.AppendWord(0);
        sub.bytes.AppendWord(0);
    } else {
        sub.bytes.AppendDWord(0xc);
    }
    sub.bytes.AppendWord((unsigned short)a3);
    sub.bytes.AppendWord(*(unsigned short *)((char *)&a3 + 2));
    ResetFileBlock(0);
}
}
