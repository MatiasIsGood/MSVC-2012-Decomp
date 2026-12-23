// Library tree member from dbg.obj: _Tree_unchecked_const_iterator::operator--.
#include <set>

// The original keeps _Max out of line; the shipped xtree lets c2 inline it.
template<> __declspec(noinline)
std::_Tree_val<std::_Tree_simple_types<unsigned long> >::_Nodeptr
std::_Tree_val<std::_Tree_simple_types<unsigned long> >::_Max(_Nodeptr _Pnode)
{	// return rightmost node in subtree at _Pnode
	while (!_Isnil(_Right(_Pnode)))
		_Pnode = _Right(_Pnode);
	return (_Pnode);
}

// @ 0x101be700 exact
template class std::set<unsigned long>;
