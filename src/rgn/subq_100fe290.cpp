// @ 0x100fe290 open 94% layout: all code inline here vs the profiled original's 199-byte cold fixup piece; prove_layout cannot map the blocks 94%
// std::_Tree<std::_Tset_traits<tagLOCBLK *, std::less<tagLOCBLK *>,
//     UTCPoolAllocator<0, tagLOCBLK *>, false> >::_Insert_at from rgn.obj (the red-black insert fixup).
#include "pool.h"
#include <set>
#include <utility>

struct tagLOCBLK;

typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlkSet;

template class std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> >;
