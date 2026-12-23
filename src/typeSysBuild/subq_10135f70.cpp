// @ 0x10135f70 exact
// Library unordered_map member from typeSysBuild.obj.
// The original has no exception machinery: /EHs-c- keeps the cleanup out of the constructor.
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagRICHTYPE;
template class std::unordered_map<unsigned int, tagRICHTYPE *, std::hash<unsigned int>, std::equal_to<unsigned int>, UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> > >;
