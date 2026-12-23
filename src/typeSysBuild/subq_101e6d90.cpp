// build: /Ob0
// @ 0x101e6d90 open 58% inline: the original's older STL kept _End, operator!=, _Uhash_compare::operator() and erase as calls (two are ICF-merged names); /Ob0 is closest, it also loses the tiny accessors the original inlined
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> >, false> UIntTraits35;
typedef std::_Hash<UIntTraits35> UIntHash35;

// _Hash::insert(_Valty&&) instantiates the member template
// _Insert(pair<const unsigned, unsigned>&, _List_unchecked_iterator).
void probe_insert(UIntHash35 &h)
{
    h.insert(std::make_pair(1u, 2u));
}
