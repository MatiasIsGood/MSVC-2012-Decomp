// @ 0x101cda80 open 89% frame: the original has a 4-byte pad slot (push ecx/pop ecx) and calls _Min/_Max, whose COMDATs were folded with the unsigned long tree's in the original link; here they stay the LISTER_BUFFER instantiation (and the arg arrives in eax, one mov more)
// Library container members from list.obj.
#include "fleet/list_s050.h"
#include <set>

// The original keeps _Min and _Max out of line; their COMDATs were folded with
// the unsigned long tree's, whose name survived.
typedef std::_Tree_node<LISTER_BUFFER *, void *> *ListerNodePtr;
template <> __declspec(noinline) ListerNodePtr
std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >::_Min(ListerNodePtr);
template <> __declspec(noinline) ListerNodePtr
std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >::_Max(ListerNodePtr);

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<8, unsigned long> >;
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
