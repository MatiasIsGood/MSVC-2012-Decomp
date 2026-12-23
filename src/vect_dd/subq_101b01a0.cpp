// vect_dd.obj: _Tree_unchecked_const_iterator::operator++ for the
// pair<unsigned long, __int64> -> Tuple* map.
#include <xtree>

class Tuple;

typedef std::_Tree_val<std::_Tree_simple_types<
    std::pair<std::pair<unsigned long, __int64> const, Tuple *> > > Val;

// The original keeps _Min out of line; a declaration keeps the call a call.
template <> __declspec(noinline) Val::_Nodeptr Val::_Min(Val::_Nodeptr);

// @ 0x101b01a0 forced 0,1,5,6,7,3,4,2
template class std::_Tree_unchecked_const_iterator<Val>;
