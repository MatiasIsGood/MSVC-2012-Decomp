// @ 0x102284d0 exact
// Hand-declared std scaffolding: the names below must mangle exactly as the
// real library ones so _Construct and the insert it calls line up.
namespace std
{
template<class _Ty>
class allocator;

template<class _Ty>
struct _Simple_types;

template<class _Val_types>
class _Vector_val;

template<class _Myvec>
class _Vector_const_iterator;

template<class _Myvec>
class _Vector_iterator;

template<class _Ty, class _Alloc>
class vector;
}

template<class _Ty>
struct std::_Simple_types
{	// traits for the vector value types
	typedef _Ty value_type;
	typedef _Ty *pointer;
	typedef const _Ty *const_pointer;
	typedef _Ty& reference;
	typedef const _Ty& const_reference;
	typedef unsigned int size_type;
	typedef int difference_type;
};

template<class _Val_types>
class std::_Vector_val
{	// storage for a vector
public:
	typedef typename _Val_types::value_type value_type;
	typedef typename _Val_types::pointer pointer;
	typedef typename _Val_types::const_pointer const_pointer;
	typedef typename _Val_types::reference reference;
	typedef typename _Val_types::const_reference const_reference;
	typedef typename _Val_types::size_type size_type;
	typedef typename _Val_types::difference_type difference_type;

	value_type *_Myfirst;
	value_type *_Mylast;
	value_type *_Myend;
};

template<class _Myvec>
class std::_Vector_const_iterator
{	// iterator for a nonmutable vector
public:
	typedef typename _Myvec::const_pointer pointer;

	_Vector_const_iterator()
		: _Ptr(0)
		{	// construct with null pointer
		}

	_Vector_const_iterator(pointer _Parg, const void *)
		: _Ptr(_Parg)
		{	// construct with pointer _Parg
		}

	pointer _Ptr;
};

template<class _Myvec>
class std::_Vector_iterator
	: public std::_Vector_const_iterator<_Myvec>
{	// iterator for a mutable vector
public:
	typedef std::_Vector_iterator<_Myvec> _Myiter;
	typedef std::_Vector_const_iterator<_Myvec> _Mybase;

	_Vector_iterator()
		{	// construct with null pointer
		}

	_Vector_iterator(typename _Myvec::pointer _Parg, const void *_Pvector)
		: _Mybase(_Parg, _Pvector)
		{	// construct with pointer _Parg
		}
};

template<class _Ty, class _Alloc>
class std::vector
{	// hand-declared so _Construct and insert have the library's mangled names
public:
	typedef _Vector_val<_Simple_types<_Ty> > _Myvec;
	typedef _Vector_iterator<_Myvec> iterator;
	typedef _Vector_const_iterator<_Myvec> const_iterator;

	iterator begin()
		{	// return iterator for beginning of mutable sequence
		return (iterator(this->_Myfirst, this));
		}

	template<class _Iter>
	iterator insert(const_iterator _Where, _Iter _First, _Iter _Last);

	template<class _Iter>
	void _Construct(_Iter _First, _Iter _Last)
		{	// initialize with [_First, _Last)
		insert(begin(), _First, _Last);
		}

	_Ty *_Myfirst;
	_Ty *_Mylast;
	_Ty *_Myend;
};

template void std::vector<char, std::allocator<char> >::_Construct<char *>(char *, char *);
