// @ 0x10132540 forced 0,2/1
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> >::_Hashval,
// ICF-folded with the other pool instantiations listed at the address.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > > Uu37;
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> > >;
