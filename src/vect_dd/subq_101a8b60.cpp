// @ 0x101a8b60 forced 0,2,3,7,4,5,1,6
// std::_Tree<...>::_Rrotate from vect_dd.obj, emitted by the explicit instantiation below.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;
typedef std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >, false> TuplePairTraits;

template class std::_Tree<TuplePairTraits>;
