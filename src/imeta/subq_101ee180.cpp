// @ 0x101ee180 exact
// 0x101ee180 is std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<unsigned int> > >
//   ::operator-(int) const, the _Off == 1 clone: the offset is decremented between two
//   copies of the iterator. The classes are declared here by hand (same names, so the same
//   mangled names) because the copy constructor has to stay an out-of-line call, as in the
//   original, and the copy constructor of the real <deque> iterator is implicitly defined
//   inside the class, where the compiler always inlines it.

namespace std {

template<class _Ty>
struct _Simple_types
{
	typedef _Ty value_type;
	typedef unsigned int size_type;
	typedef int difference_type;
};

template<class _Ty>
struct _Deque_simple_types
	: _Simple_types<_Ty>
{
	typedef _Ty **_Mapptr;
};

template<class _Val_types>
class _Deque_val
{
public:
	typedef typename _Val_types::value_type value_type;
	typedef typename _Val_types::size_type size_type;
	typedef typename _Val_types::difference_type difference_type;
};

template<class _Mydeque>
class _Deque_const_iterator
{
public:
	typedef _Deque_const_iterator<_Mydeque> _Myiter;
	typedef typename _Mydeque::difference_type difference_type;

	_Deque_const_iterator(const _Myiter&);	// defined in the original object, never inlined there

	void *_Myproxy;		// std::_Iterator_base12
	void *_Mynextiter;
	unsigned int _Myoff;
};

template<class _Mydeque>
class _Deque_iterator
	: public _Deque_const_iterator<_Mydeque>
{
public:
	typedef _Deque_iterator<_Mydeque> _Myiter;
	typedef _Deque_const_iterator<_Mydeque> _Mybase;
	typedef typename _Mydeque::difference_type difference_type;

	_Myiter operator-(difference_type) const
	{
		_Myiter _Tmp = *this;
		return (_Tmp += -1);
	}

	_Myiter& operator+=(difference_type _Off)
	{
		this->_Myoff += _Off;
		return (*this);
	}
};

}

typedef std::_Deque_val<std::_Deque_simple_types<unsigned int> > _Deque_val_uint;
typedef std::_Deque_iterator<_Deque_val_uint> _Deque_iter_uint;

// odr-use so operator- is emitted
_Deque_iter_uint (_Deque_iter_uint::*g_101ee180_p)(int) const = &_Deque_iter_uint::operator-;
