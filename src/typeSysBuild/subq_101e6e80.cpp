// @ 0x101e6e80 open 57% inline: the original's older STL kept _End, operator!=, _Uhash_compare::operator() and the node erase as calls while inlining _Begin and the splice
// build: /Ob0
// Library _Hash member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
//     std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>, std::equal_to<unsigned short *> >,
//     UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >, false> >::_Insert
// Naming _Hash itself (the map's base) instantiates its members, _Insert among them.
// _Nil_obj is the empty _Nil the insert helpers are called with; it has no public
// name, so it is spelled with the address of the original's byte (0x103fa94e).
#define _Nil_obj g_103fa94e
#include "pool.h"
#include <unordered_map>
#include <utility>

namespace TypeSystem { class PdbTRP; }

typedef std::_Umap_traits<unsigned short *, TypeSystem::PdbTRP *,
    std::_Uhash_compare<unsigned short *, std::hash<unsigned short *>,
        std::equal_to<unsigned short *> >,
    UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> >,
    false> Updb37;

template class std::_Hash<Updb37>;
