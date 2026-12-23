// @ 0x101a8910 open 97% layout: the throw block is cross-jumped into a shared cold stub in the original and the rotation calls carry ICF-aliased names
// Library map member from vect_dd.obj: _Tree::_Insert_at for the
// pair<unsigned long, __int64> -> Tuple * map.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

template class std::map<std::pair<unsigned long, __int64>, Tuple *,
    std::less<std::pair<unsigned long, __int64> >,
    UTCPoolAllocator<33, std::pair<std::pair<unsigned long, __int64>, Tuple *> > >;
