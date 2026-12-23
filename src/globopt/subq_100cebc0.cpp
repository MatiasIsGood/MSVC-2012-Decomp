// @ 0x100cebc0 forced 0,2,3,4,10,6,7,5,8,9,1
// Library tree member from globopt.obj: _Tree_unchecked_const_iterator::operator-- for the tagBV map.
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<unsigned int const, tagBV *> > > BvVal;

template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;

// The original keeps _Max out of line; a declaration keeps the call a call.
template<> __declspec(noinline) BvVal::_Nodeptr BvVal::_Max(BvVal::_Nodeptr);

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;
