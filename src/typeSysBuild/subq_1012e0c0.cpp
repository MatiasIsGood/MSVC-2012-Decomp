// @ 0x1012e0c0 exact
// Library unordered_multimap members from typeSysBuild.obj.
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

template class std::unordered_multimap<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > >;
