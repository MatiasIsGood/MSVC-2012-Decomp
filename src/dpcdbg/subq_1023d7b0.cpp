// build: ltcg
// @ 0x1023d7b0 forced frame align pad
// std::_Tree<...>::insert(_Valty&&) for the unsigned-int count map (dpcdbg.obj).
// The template overload is picked because the pair from make_pair has a
// non-const key, which is not the tree's value_type.
#include "pool.h"
#include <map>
#include <utility>

typedef std::map<unsigned int, long, std::less<unsigned int>,
                 UTCPoolAllocator<8, std::pair<unsigned int, long> > > CountMap;

void subq_1023d7b0_probe(CountMap &map, unsigned int key, long value)
{
    map.insert(std::make_pair(key, value));
}
