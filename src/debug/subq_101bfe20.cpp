// build: ltcg /D_HAS_EXCEPTIONS=0
// @ 0x101bfe20 exact
// std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Copy
// from debug.obj. The original has no exception frame (_TRY/_CATCH folded away).
#include <string>

namespace std {
// noinline: _Copy keeps the call, but the body is known so the unused second
// argument is not materialised.
template<> __declspec(noinline) char *__fastcall _Allocate<char>(unsigned int _Count, char *)
{
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof(char) < _Count)
        || (_Ptr = ::operator new(_Count * sizeof(char))) == 0)
        _Xbad_alloc();
    return (char *)_Ptr;
}

// The original's construct call was folded by the linker onto this 4-byte store.
template<> __declspec(noinline) void allocator<unsigned int>::construct(unsigned int *_Ptr, const unsigned int &_Val)
{
    ::new ((void *)_Ptr) unsigned int(_Val);
}

template<> void basic_string<char>::_Copy(size_type _Newsize, size_type _Oldlen)
{	// copy _Oldlen elements to newly allocated buffer
    size_type _Newres = _Newsize | this->_ALLOC_MASK;
    if (max_size() < _Newres)
        _Newres = _Newsize;	// undo roundup if too big
    else if (this->_Myres / 2 <= _Newres / 3)
        ;
    else if (this->_Myres <= max_size() - this->_Myres / 2)
        _Newres = this->_Myres + this->_Myres / 2;	// grow exponentially if possible
    else
        _Newres = max_size();	// settle for max_size()

    value_type *_Ptr = this->_Getal().allocate(_Newres + 1);

    if (0 < _Oldlen)
        traits_type::copy(_Ptr, this->_Myptr(), _Oldlen);	// copy existing elements

    _Tidy(true);
    allocator<unsigned int>().construct((unsigned int *)&this->_Bx._Ptr, (const unsigned int &)_Ptr);
    this->_Myres = _Newres;
    _Eos(_Oldlen);
}
}

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
