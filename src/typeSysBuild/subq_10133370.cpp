// Library unordered_map member from typeSysBuild.obj: _Hash::_End.
#include "pool.h"
#include <unordered_map>
#include <utility>

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;

// @ 0x10133370 forced 0,2,1
template class std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > >;
