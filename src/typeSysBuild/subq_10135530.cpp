// @ 0x10135530 exact
// Library unordered_map constructor from typeSysBuild.obj:
// std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
//     std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > >
//     ::unordered_map(size_type)
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;

template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, tagRICHTYPE *> > >;
