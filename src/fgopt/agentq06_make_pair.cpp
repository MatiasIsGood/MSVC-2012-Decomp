// @ 0x10166d60 forced inline ??$?0AAPAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@AAPAVTuple@@$$QAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@1@PAPAX@Z no; inline ??$?0PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@$$QAU01@PAPAX@Z no; conv ??$?0AAPAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@AAPAVTuple@@$$QAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@1@PAPAX@Z dead=3; conv ??$?0PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@$$QAU01@PAPAX@Z dead=2; frame align pad
// build: /EHs-c-
// A library make_pair from fgopt.obj, instantiated from the compiler's own headers.
#include "pool.h"
#include <utility>
#include <vector>

class Tuple;

// A call in the original. With the body in sight, c2 sees that it does nothing for the dead temporary and drops it.
template<> void std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Tidy();

template std::pair<Tuple *, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > >
std::make_pair<Tuple *&, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > >(
    Tuple *&, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > &&);
