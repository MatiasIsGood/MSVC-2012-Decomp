// @ 0x10095f30 open 96% layout: profiled build tail-jumps the cold _Xlength block out of the function; our rotate call keeps the tagSYMBOL ICF name where the original kept tagMOD's
// std::_Tree<std::_Tmap_traits<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>,
//     std::less<tagSYMBOL *>, UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > >,
//     false> >::_Insert_at from main.obj.
// The second map is instantiated too, as in library_tree.cpp: the linker folds
// identical rotate bodies and the original kept the tagMOD _Rrotate name.
#include "pool.h"
#include <map>
#include <utility>

struct tagSYMBOL;
struct tagMOD;
class WARNING_TABLE { public: short e[128][2]; };
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
typedef tagSYMBOL *SymPtr;
typedef tagMOD *ModPtr;
template class std::map<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<SymPtr>, UTCPoolAllocator<48, std::pair<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > >;
template class std::map<ModPtr, WARNING_TABLE, std::less<ModPtr>, UTCPoolAllocator<48, std::pair<ModPtr, WARNING_TABLE> > >;
