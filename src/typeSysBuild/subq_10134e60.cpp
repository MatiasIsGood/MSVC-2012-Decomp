// Library unordered_map members from typeSysBuild.obj.
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

// @ 0x10134e60 exact
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > >;
