// @ 0x101eba10 exact
// Library list member from vect_diagnostic.obj: _Incsize of a pool-33 list.
// The original is the LTCG count-1 clone: the count is never read, only `ret 4` pops it.
#include "pool.h"
#include <list>

typedef std::list<unsigned short *, UTCPoolAllocator<33, unsigned short *> > ShortPtrList;

template <> void ShortPtrList::_Incsize(unsigned int)
{
    if (max_size() - this->_Mysize - 1 < 1)
        std::_Xlength_error("list<T> too long");
    this->_Mysize += 1;
}

// Keeps the specialization emitted on its own, as in the original.
void (ShortPtrList::*g_subq_101eba10_incsize)(unsigned int) = &ShortPtrList::_Incsize;
