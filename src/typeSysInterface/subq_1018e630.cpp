// Pooled construction of a vector of unsigned ints (typeSysInterface.obj).
// build: /EHs-c-
#include "pool.h"

// The vector class is declared, not defined, so that the constructor stays a call:
// the original calls ??0?$vector@IV?$UTCPoolAllocator@$07I@@@std@@QAE@I@Z (0x1018e660)
// instead of inlining it.
namespace std {
template <class T, class Alloc>
class vector {
public:
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    explicit vector(unsigned int count);
};
}

// A T from pool Pool, constructed in place from one argument; 0 when the pool is empty.
// Arg is a forwarding reference because the public name carries the reference among the template
// arguments: an ordinary `Arg &` would name `unsigned int` there.
template <int Pool, class T, class Arg>
T *Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

// @ 0x1018e630 exact
template std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> > *
Allocate<8, std::vector<unsigned int, UTCPoolAllocator<8, unsigned int> >, unsigned int>(unsigned int &&);
