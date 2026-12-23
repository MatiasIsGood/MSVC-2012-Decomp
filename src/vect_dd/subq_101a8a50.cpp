// build: ltcg
// @ 0x101a8a50 forced frame align pad
// Library map template member from vect_dd.obj: the node maker of the map
// keyed by a pair.  The pool allocator's allocate is inlined here.
#include <map>
#include "pool.h"

class Tuple;

typedef std::pair<unsigned long, __int64> DdKey;
typedef std::pair<DdKey, Tuple *> DdValue;
typedef std::_Tree_buy<std::pair<const DdKey, Tuple *>, UTCPoolAllocator<33, DdValue> > DdTreeBuy;

DdTreeBuy::_Nodeptr (DdTreeBuy::*g_buynode0)() = &DdTreeBuy::_Buynode0;
