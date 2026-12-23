// Library container member from typeSysBuild.obj.
#include <list>
#include <utility>
#include "pool.h"

namespace TypeSystem { class PdbTRP; }
typedef std::pair<unsigned short *const, TypeSystem::PdbTRP *> PdbPair;
typedef std::list<PdbPair, UTCPoolAllocator<37, std::pair<unsigned short *, TypeSystem::PdbTRP *> > > PdbList;

// The whole list class cannot be instantiated (the pair key has no assignment), only the member the original has.
// @ 0x101af750 forced conv ?_Incsize@?$list@U?$pair@QAGPAVPdbTRP@TypeSystem@@@std@@V?$UTCPoolAllocator@$0CF@U?$pair@PAGPAVPdbTRP@TypeSystem@@@std@@@@@std@@QAEXI@Z dead=1; frame align pad
template void PdbList::_Insert<PdbPair>(PdbList::_Unchecked_const_iterator, PdbPair &&);
