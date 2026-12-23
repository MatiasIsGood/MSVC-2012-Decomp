// build: ltcg
// @ 0x10174850 open 98% other: the original's _Xlength_error block is a cold piece folded into 0x100cef40's, so it is outside this function's recorded bytes; with layout:*/1 forced it matches except that cold piece count
// std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
//     UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >, false> >::_Insert_at
// from vect.obj, instantiated for pair<const int, pair<Tuple*,Tuple*>>& and a node pointer.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > TuplePairMap;

// Insert through the template overload, which passes the value as an lvalue:
// that is the _Insert_nohint<...pair&...> and _Insert_at<...pair&...> instantiation
// the original has.
__declspec(noinline) void insert_pair(TuplePairMap &_Map, TuplePairMap::value_type &_Val)
    {
    _Map.insert(_Val);
    }
