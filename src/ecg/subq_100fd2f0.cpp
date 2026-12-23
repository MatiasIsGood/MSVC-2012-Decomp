// @ 0x100fd2f0 forced 0,2,7,5,8,9,10,6,1,3/4
// Library tree member from ecg.obj: _Tree_unchecked_const_iterator::operator-- for the
// unsigned int -> pair<Tuple *, Tuple *> map.
#include "pool.h"
#include <map>
#include <utility>

class Tuple;

typedef std::pair<int const, std::pair<Tuple *, Tuple *> > Value;
typedef std::_Tree_val<std::_Tree_simple_types<Value> > MyVal;
typedef std::_Tree_unchecked_const_iterator<MyVal> MyIter;

// The original keeps _Max out of line; the shipped xtree lets c2 inline it.
template<> __declspec(noinline)
MyVal::_Nodeptr MyVal::_Max(_Nodeptr _Pnode)
{	// return rightmost node in subtree at _Pnode
	while (!_Isnil(_Right(_Pnode)))
		_Pnode = _Right(_Pnode);
	return (_Pnode);
}

void probe(MyIter _It)
{	// emits the iterator's operator-- with _Max kept a call
	--_It;
}
