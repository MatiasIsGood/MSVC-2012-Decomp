#include <list>
#include "pool.h"

struct InlinedFrame;

// @ 0x101dac20 forced frame align pad
template class std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> >;
