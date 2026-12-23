// build: ltcg
// @ 0x101320e0 open 48% inline: the original inlines _Hashval (FNV-1a), _Buynode_if_nil (call _Buynode0 + _Incsize) and the splice pointer fixups; this explicit instantiation keeps _Hashval, _List::_Insert and _Unchecked_splice as calls
// std::_Hash<_Umap_traits<unsigned int, unsigned int, ...> >::_Insert from typeSysBuild.obj.
// $00 in _Umap_traits = _Mfl 1: this is the multimap's _Hash, not the map's.
#include <unordered_map>
#include <utility>
#include "pool.h"

typedef std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> > UintHashCmp;
typedef std::_Umap_traits<unsigned int, unsigned int, UintHashCmp,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, true> UintTraits;
typedef std::_Hash<UintTraits> Hash;

typedef std::pair<unsigned int const, unsigned int> Node;

template Hash::_Pairib Hash::_Insert<Node, std::_Nil>(Node &&, std::_Nil);
