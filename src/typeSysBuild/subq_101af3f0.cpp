// @ 0x101af3f0 open 88% layout: block placement only (error path, the two size_t->float sign-fixup blocks and the final rehash branch are cold/shared differently); prove_layout cannot map the blocks (158 vs 136 hot bytes)
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
//     std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::rehash(unsigned int).
#include <unordered_map>
#include "pool.h"

namespace TypeSystem { class PdbTRP; }

typedef std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> > PdbHash;

template void PdbHash::rehash(unsigned int);
