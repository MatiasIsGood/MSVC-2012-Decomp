// build: ltcg
// @ 0x101a87c0 forced frame align pad
// Library map member from vect_dd.obj: insert of a pair by rvalue.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::_Tree<std::_Tmap_traits<std::pair<unsigned long, __int64>, Tuple *,
                                     std::less<std::pair<unsigned long, __int64> >,
                                     UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> >,
                                     false> >
    DdTree;

template DdTree::_Pairib DdTree::insert<std::pair<std::pair<unsigned long, __int64>, Tuple *> >(
    std::pair<std::pair<unsigned long, __int64>, Tuple *> &&);
