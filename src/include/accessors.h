// Reading a field through a small inline accessor with an assertion, which is an __assume in a release build.
//
// c2.dll reads many fields again where a plain `p->field` would be read once. Accessors of this form give those reads:
// the __assume makes c2 (GoptSingleUseCopyProp) keep each result as a value of its own, so equal reads are not merged.
// See docs/codegen.md. That c2's own source has such accessors is inferred from the code.
//
// CHECKED_READ(sym) defines Read_sym(p), which is p->sym.
#pragma once

#define CHECKED_READ(field) \
    template<class T> static __forceinline auto Read_##field(T *p) -> decltype(p->field) \
    { \
        __assume(p != 0); \
        return p->field; \
    }
