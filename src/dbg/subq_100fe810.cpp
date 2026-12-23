// build: ltcg
// @ 0x100fe810 open 86% inline: the original keeps _Umove/_Ufill out of line and calls the folded _Grow_to (vector<unsigned int, pool 8>) and _Xlen (vector<char>), while the header inlines _Umove into _Uninit_move and _Ufill into _Uninit_fill_n; the profile also moved the room-left path to the cold area
// std::vector<_List_unchecked_iterator<...>, _Wrap_alloc<UTCPoolAllocator<4, ...> > >::_Insert_n
// from dbg.obj: the bucket vector of a map<char const *, unsigned int>.
// The helpers stay out of line in the original, so the instantiation is made with inlining off.
#include <list>
#include <vector>
#include <utility>
#include "pool.h"

typedef std::pair<char const *const, unsigned int> Pair;
typedef std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<Pair> > > BucketIt;
typedef std::vector<BucketIt, std::_Wrap_alloc<UTCPoolAllocator<4, BucketIt> > > BucketVec;
typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<BucketIt> > > BucketConstIt;

template BucketVec::iterator BucketVec::_Insert_n(BucketConstIt, unsigned int, BucketIt const &);
