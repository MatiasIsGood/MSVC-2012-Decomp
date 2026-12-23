// @ 0x1012ee40 exact
// Library unordered_map constructor from typeSysBuild.obj:
// std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
//     std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >
//     ::unordered_map(size_type)
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >;
