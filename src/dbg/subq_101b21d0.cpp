// @ 0x101b21d0 forced frame align pad
// std::_Tree_buy<std::pair<const _GUID, tagMOD *>, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >
// from dbg.obj: allocates a tree node and points its three link fields at the head.
#include "pool.h"
#include <map>

struct tagMOD;
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };

template class std::_Tree_buy<std::pair<const _GUID, tagMOD *>,
                             UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > >;
