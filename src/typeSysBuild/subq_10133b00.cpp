// build: ltcg
// @ 0x10133b00 open 35% inline: with the real <unordered_map> and an explicit instantiation of _Insert the helpers (_Buynode0, _Uhash_compare/equal_to, _Insert_bucket, _Check_size) are inlined away; the original keeps them as calls
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<_Umap_traits<unsigned int, unsigned int,
//     _Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false>
//     >::_Insert<std::pair<unsigned int const, unsigned int>, std::_Nil>
#include "pool.h"
#define private public
#include <unordered_map>
#undef private
#include <utility>

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> Uu38Traits;
typedef std::_Hash<Uu38Traits> Uu38Hash;

#pragma inline_depth(0)
template std::pair<Uu38Hash::iterator, bool> Uu38Hash::_Insert<
    std::pair<const unsigned int, unsigned int>, std::_Nil>(
    std::pair<const unsigned int, unsigned int> &&, std::_Nil);
#pragma inline_depth()
