// @ 0x10137600 exact
// std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Incsize(unsigned). The original is the
// count-1 clone (it never reads its argument: max_size() - _Mysize - 1 vs 1), so specialize it.
#include "pool.h"
#include "tuple.h"
#include <list>

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;

template <>
void TupleList::_Incsize(size_type)
{
    if (max_size() - _Mysize - 1 >= 1)
    {
        _Mysize += 1;
        return;
    }
    _Xlength_error("list<T> too long");
}

template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >;
