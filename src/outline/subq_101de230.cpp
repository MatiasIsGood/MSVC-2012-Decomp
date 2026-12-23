#include <list>
#include "pool.h"

struct tagSYM;

// @ 0x101de230 forced frame align pad
template class std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >;
