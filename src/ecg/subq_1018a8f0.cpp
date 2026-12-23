// std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Buynode from ecg.obj.
#include "pool.h"
#include <list>

class Tuple;

template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *> >;

// @ 0x1018a8f0 forced frame align pad
