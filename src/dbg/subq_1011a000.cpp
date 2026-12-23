// build: /GS
// DebugSSymbols::db_procinfo: the tail of a procedure record (type, offset+segment, flags).
struct tagSYMBOL;
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    void Append(const void *, unsigned, void **);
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
    void Append(const T &item);
    void Append(const T items[], unsigned n);
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;

namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
struct Relocation {
    int kind;
    unsigned offset;
    struct tagSYMBOL *symbol, *target;
};
class DebugSSubsection {
public:
    int kind;
    SymbolBuffer<1024> bytes;
    CPPCollectionClasses::Array<Relocation, 16, PoolAlloc0> relocations;
    __forceinline ~DebugSSubsection() {}
};
class DebugSSymbols : public DebugSSubsection {
    int field_530, field_534, field_538;
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(struct tagLOCBLK *, void *);
protected:
    virtual void db_funcend();
private:
    void db_procinfo(struct tagSYMBOL *);
    void db_procstart(struct tagSYMBOL *);
    void db_thunk(struct tagSYMBOL *);
};
}

struct tagLOCBLK;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;          // 0x20
    char field_24[8];
    int field_2c;               // 0x2c
    char field_30[4];
    unsigned char field_34;     // 0x34
    char field_35[6];
    unsigned bits;              // 0x3b
    char field_3f[0x19];
    struct tagSYMINFO *field_58; // 0x58
    unsigned field_5c;          // 0x5c
};
#pragma pack(pop)

struct tagSYMINFO {
    char field_0[0x50];
    int field_50;               // 0x50
};

struct TlsFunc {
    tagSYMBOL *field_0;         // 0x00
    char pad_4[0x1c];
    unsigned field_20;          // 0x20
    char pad_24[0x10];
    unsigned char field_34;     // 0x34
    char pad_35[6];
    unsigned field_3b;          // 0x3b
    char pad_3f[0x19];
    tagSYMINFO *field_58;       // 0x58
    char pad_5c[0x88];
    unsigned field_e4;          // 0xe4
};

extern __declspec(thread) TlsFunc *tls_dccc;
extern __declspec(thread) int tls_123f4;

namespace DebugInfoClasses {
static __forceinline void PutByte(SymbolBuffer<1024> &buffer, const unsigned char &value)
{
    buffer.GrowableBuffer::Append(&value, 1, 0);
    buffer.count++;
}
static __forceinline void AppendDWord(SymbolBuffer<1024> &buffer, unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    buffer.AppendWord(words[0]);
    buffer.AppendWord(words[1]);
}
}
void GenerateReloc(int kind, tagSYMBOL *sym, int off);
int get_ipIsNoReturn(int *p);

// @ 0x1011a000 open 65%
void DebugInfoClasses::DebugSSymbols::db_procinfo(tagSYMBOL *sym)
{
    AppendDWord(bytes, sym->field_2c);
    if (tls_123f4 == 0)
        GenerateReloc(0, sym, 0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    unsigned char flags = 0;
    TlsFunc *func = tls_dccc;
    if (func->field_e4 & 0x80000) {
        if (sym->field_5c & 0x800000)
            flags |= 0x40;
        else {
            PutByte(bytes, flags);
            return;
        }
    }
    tagSYMBOL *cur = func->field_0;
    if (cur->field_20 & 0x80) {
        flags = 8;
    } else if (cur->field_34 == 4 && ((cur->bits >> 15) & 1) && get_ipIsNoReturn(&cur->field_58->field_50)) {
        flags = 8;
    } else {
        flags = 0;
    }
    PutByte(bytes, flags);
}
