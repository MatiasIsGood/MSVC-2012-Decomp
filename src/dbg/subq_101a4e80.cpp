// build: /GS
// @ 0x101a4e80 open 60%
// DebugInfoClasses::DebugSSymbols::db_constant(tagSYMBOL *): S_CONSTANT (0x1107) record:
// length, type, the numeric leaf of the value and the name (see the 2005 reference dbg.c).
#include <string.h>
#include <assert.h>

struct tagSYMBOL {
    char field_0[0x2c];
    unsigned field_2c;
    char field_30[0x38];
    char field_68[8];
    short field_70;
};
char *und_name_aux(tagSYMBOL *, int, int);

namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator;
template<class T, int N, class Alloc> class Array {
public:
    void Append(const T &);
    void Append(const T *const, unsigned);
};
}
namespace DebugInfoClasses {
using namespace CPPCollectionClasses;
template<int N> class SymbolBuffer : public Array<unsigned char, N, PooledMemoryAllocator<0> > {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
class DebugSSubsection {
protected:
    unsigned field_0;
};
class DebugHeader { unsigned field_0; };
class DebugSSymbols : public DebugHeader, public DebugSSubsection {
    SymbolBuffer<1024> buffer;
    int db_numeric(char *out, __int64 v);
    void db_constant(tagSYMBOL *sym);
};

void DebugSSymbols::db_constant(tagSYMBOL *sym)
{
    char leaf[0x104];
    __int64 val;
    char *name;
    unsigned len;
    int n;

    switch ((int)sym->field_70 - 1) {
    case 0: val = *(signed char *)&sym->field_68[0]; break;
    case 1: val = *(short *)&sym->field_68[0]; break;
    case 3: val = *(int *)&sym->field_68[0]; break;
    case 7: val = *(__int64 *)&sym->field_68[0]; break;
    default: assert(0); val = 0; break;
    }
    name = und_name_aux(sym, 0, 1);
    len = (unsigned)strlen(name);
    n = db_numeric(leaf, val);
    buffer.AppendWord((unsigned short)((len + n + 7) & 0xffff));
    buffer.AppendWord(0x1107);
    buffer.AppendDWord(sym->field_2c);
    buffer.Append((unsigned char *)leaf, n);
    buffer.Append((unsigned char *)name, len + 1);
}
}
