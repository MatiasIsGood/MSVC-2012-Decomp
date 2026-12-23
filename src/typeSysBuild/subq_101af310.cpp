// @ 0x101af310 exact
// build: ltcg /EHs-c-
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>, std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;

template class std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>, std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > >;
