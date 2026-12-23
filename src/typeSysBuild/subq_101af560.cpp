// @ 0x101af560 exact
// typeSysBuild.obj: _Hash member of the map from a PDB key to a type record, pool 37.
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > Updb37;

template class std::unordered_map<unsigned short *, TypeSystem::PdbTRP *, std::hash<unsigned short *>,
    std::equal_to<unsigned short *>, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > >;

void Updb37_insert(Updb37 &map, std::pair<unsigned short *const, TypeSystem::PdbTRP *> &&value)
{
    map.insert(std::move(value));
}
