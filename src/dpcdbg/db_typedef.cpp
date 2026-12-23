// Writes a user-defined type record with the symbol's undecorated name.
#include <string.h>
#pragma intrinsic(strlen)
struct tagSYMBOL;
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
namespace CPPCollectionClasses {
template <int N> class PooledMemoryAllocator;
template <class T, int N, class Alloc> struct Array {
    char *data;
    unsigned size;
    unsigned capacity;
    bool owns;
    T storage[N];
    unsigned count;
    void Append(const T *const, unsigned);
};
}
namespace DebugInfoClasses {
template <int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, CPPCollectionClasses::PooledMemoryAllocator<0> > {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
struct DPCDebugSSymbols {
    void *vtable;
    int field_4;
    SymbolBuffer<1024> buffer;
    void db_typedef(tagSYMBOL *, unsigned long);
    void UpdateOffset();
};
// @ 0x10240b10 exact
void DPCDebugSSymbols::db_typedef(tagSYMBOL *sym, unsigned long type)
{
    char *name = und_name_aux(sym, 0, 0);
    unsigned size = strlen(name) + 1;
    buffer.AppendWord(size + 6);
    buffer.AppendWord(0x1108);
    buffer.AppendDWord(type);
    buffer.Append((const unsigned char *)name, size);
    UpdateOffset();
}
}
