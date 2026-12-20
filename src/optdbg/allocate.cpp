// Pooled Allocate helpers (optdbg.obj).
// build: /EHs-c-
#include "fleet/optdbg_s038.h"

template <int Pool, class T, class A, class B>
T *Allocate(A &&func, B &&syms)
{
    char *mem = getmem(Pool, sizeof(T));
    T *result;
    if (mem)
        result = new (mem) T(func, syms);
    else
        result = 0;
    return result;
}

// @ 0x101daa40 forced frame align pad

template <int Pool, class T, class A, class B, class C>
T *Allocate(A &&a, B &&b, C &&c)
{
    char *mem = getmem(Pool, sizeof(T));
    T *result;
    if (mem)
        result = new (mem) T(a, b, c);
    else
        result = 0;
    return result;
}

// @ 0x101daa00 forced frame align pad
template OptDbg::SymDefRangeInfo *Allocate<8, OptDbg::SymDefRangeInfo,
    const char *&, unsigned long &, CV_LVARFLAGS &>(
    const char *&, unsigned long &, CV_LVARFLAGS &);
template OptDbg::CDbgInfoGenerator *Allocate<8, OptDbg::CDbgInfoGenerator,
    tagFUNC *&, DebugInfoClasses::DebugSOptimizedCodeSymbols *const>(
    tagFUNC *&, DebugInfoClasses::DebugSOptimizedCodeSymbols *const &&);
