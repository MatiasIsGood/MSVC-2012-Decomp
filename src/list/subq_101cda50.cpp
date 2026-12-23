// build: ltcg
// @ 0x101cda50 exact
// std::map<tagMOD *, ListerSet>::_Buynode from list.obj.
#define _HAS_EXCEPTIONS 0
#include "fleet/list_s050.h"
#include <map>
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
