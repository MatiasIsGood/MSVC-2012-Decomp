// build: ltcg
// @ 0x102285e0 open 72% regalloc: the original's arguments sit 4 bytes higher (the whole-program link passes the hidden return pointer on the stack too and the tag in a register); our link inlines the iterator helpers into the loop
// Library template member from p2dpc.obj: std::_Copy_impl for vector<bool> iterators.
#include <vector>

typedef std::vector<bool>::iterator _Vb_it;
template _Vb_it std::_Copy_impl<_Vb_it, _Vb_it>(
	_Vb_it, _Vb_it, _Vb_it, std::_Nonscalar_ptr_iterator_tag);
