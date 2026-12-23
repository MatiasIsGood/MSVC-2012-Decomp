// typeSysBuild.obj: _Hash members of the map from an id to a (int, long) pair, pool 36.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > Upl36;

// @ 0x1012fe80 exact
template class std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > >;

void Upl36_insert(Upl36 &map, std::pair<const unsigned int, std::pair<int, long> > &&value)
{
    map.insert(std::move(value));
}
