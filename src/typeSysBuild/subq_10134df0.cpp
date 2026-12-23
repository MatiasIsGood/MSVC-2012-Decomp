// @ 0x10134df0 exact
// Allocate<34, std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *>>>
// from typeSysBuild.obj: pool allocation plus placement default construction.
#include "pool.h"
#include <vector>

struct tagRICHTYPE;

template<int Pool, class T>
T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T() : 0;
}

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> > Richtypes;

template Richtypes *Allocate<34, Richtypes>();
