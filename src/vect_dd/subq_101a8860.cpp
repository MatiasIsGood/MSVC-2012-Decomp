// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101a8860 forced 0,4,5,6,7,8,13,1,2,3,9,10,11/12
// Library tree members from vect_dd.obj.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::pair<const std::pair<unsigned long, __int64>, Tuple *> TupleEntry;
typedef std::_Tree_val<std::_Tree_simple_types<TupleEntry> > TupleTree;

// The original keeps these as calls instead of inlining them.
namespace std {
template <> __declspec(noinline) bool operator< <unsigned long, __int64>(
    const pair<unsigned long, __int64> &_Left, const pair<unsigned long, __int64> &_Right)
{
    return (_Left.first < _Right.first
        || !(_Right.first < _Left.first) && _Left.second < _Right.second);
}

template <> __declspec(noinline) bool _Tree_const_iterator<TupleTree>::operator==(
    const _Tree_const_iterator<TupleTree> &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}
}

template class std::map<std::pair<unsigned long, __int64>, Tuple *, std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > >;
