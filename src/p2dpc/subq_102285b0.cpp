// @ 0x102285b0 open 88% frame: 4-byte align pad; the original passes the empty tag in the first stack slot (its callee's ABI), which cl 17.00.61030 cannot produce while keeping the tag-last callee symbol
// std::_Copy_impl<_Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
//                 _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > >
// from the vector<bool> code paths used by <regex>.
#include <vector>

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

template VbIt std::_Copy_impl<VbIt, VbIt>(VbIt, VbIt, VbIt);
