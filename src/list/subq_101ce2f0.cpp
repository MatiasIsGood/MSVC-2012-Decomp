// build: /EHs-c- /Ob0
// The original c2.dll was built with exceptions off in the STL.
#define _HAS_EXCEPTIONS 0
// Library container members from list.obj.
#include "fleet/list_s050.h"
#include <set>
#include <map>
#include <string>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;

// @ 0x101ce2f0 open 73% inline: the original's mix (lower_bound/end/_Key/_Getcomp inlined, ==/less/insert/_Tidy kept as calls) matches no /Ob setting; /Ob0 keeps the calls but misses the inlined ones
template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
