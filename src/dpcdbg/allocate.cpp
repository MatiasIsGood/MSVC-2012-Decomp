// Pool allocations with in-place construction, as emitted in this object file.
#include "pool.h"
#include <new>

struct tagFUNC;

namespace DebugInfoClasses {

struct BytecodeRange {
    int a, b;
    BytecodeRange() : a(0x7fffffff), b(0x80000000) {}
};

class HLSLDbgInfo { public: __declspec(nothrow) HLSLDbgInfo(); char filler[0x28]; };

class DPCDebugSSymbols;
class CDPCDbgInfoGenerator {
public:
    __declspec(nothrow) CDPCDbgInfoGenerator(tagFUNC *, DPCDebugSSymbols *);
    char filler[0x70];
};

} // namespace DebugInfoClasses

template <int Pool, class T> T *__fastcall Allocate()
{
    char *p = getmem(Pool, sizeof(T));
    if (p)
        return new (p) T;
    return 0;
}

template <int Pool, class T, class A1, class A2> T *__fastcall Allocate(A1 a1, A2 &&a2)
{
    char *p = getmem(Pool, sizeof(T));
    if (p)
        return new (p) T(a1, a2);
    return 0;
}

// @ 0x1023c6e0 exact
template DebugInfoClasses::BytecodeRange *__fastcall Allocate<8, DebugInfoClasses::BytecodeRange>();

// @ 0x1023c7c0 forced frame align pad
template DebugInfoClasses::HLSLDbgInfo *__fastcall Allocate<8, DebugInfoClasses::HLSLDbgInfo>();

// @ 0x1023c790 exact
typedef tagFUNC *FuncPtr;
typedef DebugInfoClasses::DPCDebugSSymbols *const SymConstPtr;
template DebugInfoClasses::CDPCDbgInfoGenerator *__fastcall
Allocate<8, DebugInfoClasses::CDPCDbgInfoGenerator, FuncPtr &, SymConstPtr>(FuncPtr &, SymConstPtr &&);
