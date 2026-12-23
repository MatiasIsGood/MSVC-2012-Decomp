// std::make_pair for a tagMOD / ListerSet pair from list.obj.
// build: /EHs-c-
#include "fleet/list_s050.h"
#include <set>
#include <utility>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;

// @ 0x101ce110 open 65% inline: c2 inlines the pair constructors
template std::pair<tagMOD *, ListerSet> std::make_pair<tagMOD *&, ListerSet>(tagMOD *&, ListerSet &&);
