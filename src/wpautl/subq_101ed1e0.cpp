// @ 0x101ed1e0 open 72% inline: less<tagMOD*> and the iterator compares are inlined in ours, called (ICF-folded names) in the original; _Leftish dead in the original clone 72%
// build: ltcg /EHs-c- /D_HAS_EXCEPTIONS=0
// Library tree member from wpautl.obj: the hint-free insert of the warning table map.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;

typedef std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, ModWarning>, false> WarningTraits;
typedef std::_Tree<WarningTraits> WarningTree;

// The insert templates belong to std::_Tree, the base of std::map, so they are named through it.
template WarningTree::_Pairib WarningTree::_Insert_nohint<const WarningMap::value_type &, std::_Nil>(
    bool, const WarningMap::value_type &, std::_Nil);
