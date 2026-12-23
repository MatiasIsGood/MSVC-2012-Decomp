// Library locale member from p2dpc.obj: std::collate<char>::do_transform.
// build: ltcg /EHs-c-
// The VC11 STL pieces are declared by hand: the original keeps basic_string's
// default ctor and resize out of line, which the shipped header inlines.
#include <xlocinfo.h>

namespace std {

template<class T>
class allocator { };

template<class E>
struct char_traits { };

template<class E, class T, class A>
class basic_string
{	// string of _Elem, the VC11 _String_val layout
public:
	typedef E value_type;
	typedef unsigned int size_type;

	__declspec(noinline) basic_string();
	__declspec(noinline) void resize(size_type, E _Ch = E());

	E *begin() { return _Myptr(); }
	const E *begin() const { return _Myptr(); }
	size_type size() const { return _Mysize; }

private:
	enum { _BUF_SIZE = 16 / sizeof (E) < 1 ? 1 : 16 / sizeof (E) };

	E *_Myptr() { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }
	const E *_Myptr() const { return _BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf; }

	union _Bxty
		{	// storage for small buffer or pointer to larger one
		E _Buf[_BUF_SIZE];
		E *_Ptr;
		} _Bx;

	size_type _Mysize;	// current length of string
	size_type _Myres;	// current storage reserved for string
};

template<class E, class T, class A>
__declspec(noinline)
basic_string<E, T, A>::basic_string()
	: _Mysize(0), _Myres(_BUF_SIZE - 1)
{
	_Bx._Buf[0] = E();
}

template<class E, class T, class A>
__declspec(noinline)
void basic_string<E, T, A>::resize(size_type _Newsize, E _Ch)
{	// the fill character is passed dead at both call sites
	if (_Newsize <= _Mysize)
		_Mysize = _Newsize;
	else
		for (size_type _I = _Mysize; _I < _Newsize; ++_I)
			_Bx._Buf[_I] = _Ch;
	_Mysize = _Newsize;
	_Bx._Buf[_Mysize] = E();
}

template<class E>
class collate
{	// facet for ordering sequences of elements
public:
	typedef basic_string<E, char_traits<E>, allocator<E> > string_type;

	virtual ~collate() { }

protected:
	virtual string_type do_transform(const E *, const E *) const;

private:
	unsigned int _Myrefs;
	_Collvec _Coll;	// used by _Strxfrm
};

// @ 0x1023b090 exact
template<>
collate<char>::string_type
collate<char>::do_transform(const char *_First, const char *_Last) const
{	// transform [_First, _Last) to key string
	unsigned int _Count;
	string_type _Str;

	for (_Count = _Last - _First; 0 < _Count; )
		{	// grow string if locale-specific strxfrm fails
		_Str.resize(_Count);
		if ((_Count = _Strxfrm(&*_Str.begin(),
			&*_Str.begin() + _Str.size(),
				_First, _Last, &_Coll)) <= _Str.size())
			break;
		}
	_Str.resize(_Count);
	return (_Str);
}

}	// namespace std
