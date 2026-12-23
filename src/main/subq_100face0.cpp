// @ 0x100face0 exact
// HeapAllocate<std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > > from main.obj.
#include "pool.h"
#include <vector>

struct MEMALLO;

void *p2malloc(unsigned);

template<class T> T *HeapAllocate()
{   // pool memory, default-constructed in place
    T *p = (T *)p2malloc(sizeof(T));
    if (p != 0)
        return ::new ((void *)p) T;
    return 0;
}

template std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > *
HeapAllocate<std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > >();
