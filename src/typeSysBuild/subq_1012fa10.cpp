// @ 0x1012fa10 open 19% inline: the original inlined _Insert into _Reinsert (profile-hot); our build keeps the call at every /Ob level tried
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> >::_Reinsert
// from typeSysBuild.obj, the pool-37 unsigned map of library_unordered_map.cpp.
// Only _Reinsert is instantiated: the original inlined _Insert into it.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> Traits37;
typedef std::_Hash<Traits37> Hash37;

template void Hash37::_Reinsert();
