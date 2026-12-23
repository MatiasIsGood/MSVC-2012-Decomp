// build: ltcg
// @ 0x100f2fa0 open 78% other: the real <deque> body differs in frame size, the map allocate (_Almap.allocate calls getmem here, p2malloc in the original), the ICF-folded _Uninit_copy/_Uninit_def_fill_n/_Xlen names, and the missing free import 78%
// std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::_Growmap(unsigned) from workqueue.obj.
// The original's _Growmap is the LTCG clone for the constant 1 that push_back passes.
#include "pool.h"
#include <deque>

struct tagSYMBOL;

typedef std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > SymbolDeque;

template void SymbolDeque::_Growmap(unsigned);
template void SymbolDeque::push_back(tagSYMBOL *const &);
