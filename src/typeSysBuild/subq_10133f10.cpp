// @ 0x10133f10 open 53% inline: the original keeps _Hashval, _End, the iterator comparisons, _Uhash_compare and list::_Insert out of line under ICF-folded names; the real headers inline them
// Library hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
//     std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
//     UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> >::_Insert
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagMOD;
struct tagSYMBOL;

typedef std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
    std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> Mmod34_traits;
typedef std::_Hash<Mmod34_traits> Mmod34_hash;

template class std::_Hash<Mmod34_traits>;
