// @ 0x101355a0 forced 0,1,2,3,5,7,9,10,15,4,6,8/11,12,13,14
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> >, false> >::rehash(unsigned int).
#include <unordered_map>
#include "pool.h"

struct tagRICHTYPE;

typedef std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> >, false> > RichTypeHash;

template void RichTypeHash::rehash(unsigned int);
