// build: ltcg
// Library unordered_map member from typeSysBuild.obj.
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;

typedef std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > > Uric37;
typedef std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> > Uric37Hash;

// @ 0x10133280 open 41%
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > >;

template std::pair<Uric37::iterator, bool> Uric37Hash::_Insert<Uric37::value_type, std::_Nil>(
    Uric37::value_type &&, std::_Nil);
