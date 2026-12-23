// build: ltcg
// @ 0x10174630 forced frame align pad
// The map's insert of a pair by rvalue, from vect.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <utility>

typedef std::map<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                 UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > > > PairMap;
typedef std::_Tree<std::_Tmap_traits<int, std::pair<Tuple *, Tuple *>, std::less<int>,
                                    UTCPoolAllocator<33, std::pair<int, std::pair<Tuple *, Tuple *> > >, false> >
    PairTree;

template PairTree::_Pairib PairTree::insert<std::pair<int, std::pair<Tuple *, Tuple *> > >(
    std::pair<int, std::pair<Tuple *, Tuple *> > &&);
