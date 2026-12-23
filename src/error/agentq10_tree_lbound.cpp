// Library tree member from error.obj.
#include <functional>
#include "pool.h"

struct tagLOCBLK;
// The comparison of two node pointers stays out of line in the original.
namespace std {
template<> struct less<tagLOCBLK *> {
    __declspec(noinline) bool operator()(tagLOCBLK *const &left, tagLOCBLK *const &right) const;
};
}
bool std::less<tagLOCBLK *>::operator()(tagLOCBLK *const &left, tagLOCBLK *const &right) const
{
    return left < right;
}

#include <set>
typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlockSet;

tagLOCBLK *lookup(LocBlockSet &blocks, tagLOCBLK *const &key)
{
    return *blocks.find(key);
}

// @ 0x100fa710 forced 0,4,1,3,5,2; conv ??R?$less@PAUtagLOCBLK@@@std@@QBE_NABQAUtagLOCBLK@@0@Z dead=0
template class std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> >;
