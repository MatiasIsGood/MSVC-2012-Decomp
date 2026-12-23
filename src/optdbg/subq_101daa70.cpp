// @ 0x101daa70 forced frame align pad
// Library list _Buynode from optdbg.obj.
#include <list>
#include "pool.h"

struct InlinedFrame;

template class std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> >;
