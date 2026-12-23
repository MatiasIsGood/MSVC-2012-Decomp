// build: ltcg
// @ 0x101747a0 forced 0,4,5,6,7,8,13,1,3,9,10,11,2/12
// std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
//     UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >, false> >::_Insert_nohint
// from vect.obj, instantiated for pair<const int, pair<Tuple*,Tuple*>>& and a node pointer.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

namespace std {
template<>
__declspec(noinline) bool less<int>::operator()(const int &_Left, const int &_Right) const
    {   // an empty comparator: the object address does not matter
    return (_Left < _Right);
    }

typedef _Tree_val<_Tree_simple_types<std::pair<const int, std::pair<Tuple *, Tuple *> > > > TupleTreeVal;

// The original link folded this with several other iterator comparisons; kept out of line.
template<>
bool _Tree_const_iterator<TupleTreeVal>::operator==(const _Tree_const_iterator<TupleTreeVal> &) const;
}

// Insert through the template overload, which passes the value as an lvalue:
// that is the _Insert_nohint<...pair&...> instantiation the original has.
__declspec(noinline) void insert_pair(TuplePairMap &_Map, TuplePairMap::value_type &_Val)
    {
    _Map.insert(_Val);
    }

template class std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > >;
