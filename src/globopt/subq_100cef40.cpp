// @ 0x100cef40 open 94%
// Library map members from globopt.obj: bit vectors by symbol number.
#include "pool.h"
#include <map>

struct tagSBV;
struct tagBV {
    tagSBV *head;
};

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;

void BvMapInsert(BvMap &map, const BvMap::value_type &value)
{
    map.insert(value);
}
