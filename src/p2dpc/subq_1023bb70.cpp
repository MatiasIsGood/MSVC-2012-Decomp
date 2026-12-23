// @ 0x1023bb70 open 95%
#include <vector>

// Constant-argument clone: the original link specialized resize for _Val == false,
// so the bool argument is dead and a literal false is passed to _Insert_n.
template<> void std::vector<bool, std::allocator<bool> >::resize(
	std::vector<bool, std::allocator<bool> >::size_type _Newsize, bool)
{	// determine new length, padding with false elements as needed
	bool _Val = false;
	if (size() < _Newsize)
		_Insert_n(end(), _Newsize - size(), _Val);
	else if (_Newsize < size())
		{
		const_iterator _Last = end();
		const_iterator _First = begin();
		_First += _Newsize;
		erase(_First, _Last);
		}
}

// odr-use, or the compiler drops the specialization
void (std::vector<bool, std::allocator<bool> >::*g_resize)(
	std::vector<bool, std::allocator<bool> >::size_type, bool) =
	&std::vector<bool, std::allocator<bool> >::resize;
