// @ 0x101a9960 open 100% regalloc: esi is saved in the prologue; the original saves it after the early-return test (c2 shrink-wraps; shrinkwrap:on refused with FUNC+0xc0 bits)
// build: /D_HAS_EXCEPTIONS=0
// Library tree member from wpautl.obj: _Tree::_Copy_nodes for the
// tagMOD -> WARNING_TABLE map (copy construction of the map).
#include "pool.h"
#include <map>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;

WarningMap *CopyWarningMap(const WarningMap *m)
{
    return new WarningMap(*m);
}
