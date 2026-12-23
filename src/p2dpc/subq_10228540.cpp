// @ 0x10228540 open 77%
// std::_Copy_backward<_Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
//                     _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > >
// (the tag-dispatched overload) from the vector<bool> code paths used by <regex>.
// open 77%: the original's arg homes are (tag, _First, _Last, _Dest) -- the dead
// empty tag sits in the FIRST stack slot -- while cl puts it last; and the
// original keeps operator!= and _Vb_reference::operator=(const&) out of line
// (see notes/102285b0.md: the tag-first ABI cannot be produced by source).
#include <regex>
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_iterator<VbAlloc> VbIt;

template VbIt std::_Copy_backward<VbIt, VbIt>(VbIt, VbIt, VbIt,
                                             std::_Nonscalar_ptr_iterator_tag);
