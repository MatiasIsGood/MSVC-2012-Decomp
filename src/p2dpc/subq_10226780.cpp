// @ 0x10226780 exact
// Pool allocation of a std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >.
#include <vector>
#include "pool.h"

class Tuple;

template <int Pool, class T>
T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    if (p) {
        new (p) T;
        return p;
    }
    return 0;
}

template std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *
__fastcall Allocate<8, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > >();
