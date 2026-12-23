// @ 0x101a8bb0 forced 0,2,4,5,7,3,1,6
// Library map member from vect_dd.obj:
// std::_Tree<std::_Tmap_traits<std::pair<unsigned long, __int64>, Tuple *,
//     std::less<std::pair<unsigned long, __int64> >,
//     UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> >, false> >::_Lrotate
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

template class std::map<std::pair<unsigned long, __int64>, Tuple *,
    std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > >;
