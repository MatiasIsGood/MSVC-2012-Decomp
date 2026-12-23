// @ 0x1004e950 exact
// std::set of pooled LISTER_BUFFER pointers, from refcounting.obj.
// The original clear() is the head reset alone: the _Erase walk was dropped by the
// whole-program build (a pointer's destroy is trivial and the pool's deallocate is empty).
#include "fleet/list_s050.h"
#include <set>

namespace std {
template<>
void _Tree<_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
    UTCPoolAllocator<8, LISTER_BUFFER *>, false> >::clear() _NOEXCEPT
{
    this->_Myhead->_Parent = this->_Myhead;
    this->_Myhead->_Left = this->_Myhead;
    this->_Myhead->_Right = this->_Myhead;
    this->_Mysize = 0;
}
}

template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
