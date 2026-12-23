// @ 0x1018bb80 forced 0,4,1,3,5,2
// Library tree member from dbg.obj: std::map<std::pair<tagMOD *, unsigned long>, unsigned long, ...>::_Lbound.
#include "pool.h"
#include <map>
#include <utility>

struct tagMOD;

typedef std::pair<tagMOD *, unsigned long> ModKey;
typedef std::map<ModKey, unsigned long, std::less<ModKey>,
                 UTCPoolAllocator<4, std::pair<ModKey, unsigned long> > > ModMap;

unsigned long Lookup(ModMap &m, const ModKey &key)
{
    return m.lower_bound(key)->second;
}

template class std::map<ModKey, unsigned long, std::less<ModKey>,
                        UTCPoolAllocator<4, std::pair<ModKey, unsigned long> > >;
