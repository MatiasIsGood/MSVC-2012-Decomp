// @ 0x101308f0 open 67%
// std::_Hash<_Umap_traits<unsigned int, unsigned int, ...> >::_Reinsert from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> Uu38;

template class std::_Hash<Uu38>;
