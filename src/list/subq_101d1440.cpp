// std::set<LISTER_BUFFER *> erase(first, last) from list.obj.
#include "fleet/list_s050.h"
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> > ListerVal;

// c2 inlines these in the plain header build; the original keeps the calls, so make the bodies out of line.
template<> __declspec(noinline) bool std::_Tree_const_iterator<ListerVal>::operator==(
    const std::_Tree_const_iterator<ListerVal> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

template<> __declspec(noinline) bool std::_Tree_const_iterator<ListerVal>::operator!=(
    const std::_Tree_const_iterator<ListerVal> &_Right) const
{
    return !(*this == _Right);
}

// @ 0x101d1440 forced 0,1,2,4,3,5,6
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
