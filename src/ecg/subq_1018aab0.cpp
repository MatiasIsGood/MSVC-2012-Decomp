// @ 0x1018aab0 forced frame align pad
#include <list>
#include "pool.h"

class Tuple;

template class std::list<Tuple *, UTCPoolAllocator<8, Tuple *>>;
