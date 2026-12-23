// Library map member from vect_dd.obj.
#include <map>
#include <utility>
#include "pool.h"

class Tuple;
typedef std::map<std::pair<unsigned long, __int64>, Tuple *, std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > > IntervalMap;

// @ 0x101a8830 exact
template class std::map<std::pair<unsigned long, __int64>, Tuple *, std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > >;
