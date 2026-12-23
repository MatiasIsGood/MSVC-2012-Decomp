// build: /GS /EHs-c-
// @ 0x10228b50 open 91% inline: the original keeps basic_string ctor/end/assign/operator=/_Tidy/operator== out of line (LTCG), begin/_Myptr/_Buf accessors and ~basic_string inlined; the small-TU build inlines more, and with ltcg the stand-in callees get inlined instead
// std::_Lookup_equiv<char, std::regex_traits<char> > from p2dpc.obj.
// Hand-declared STL scaffolding: the original keeps the string helpers
// (constructors, end, assign, operator=, _Tidy, operator==) out of line while
// begin(), _Buf::_Size/_Str and ~basic_string are inlined.

namespace std {

template<class _Elem> struct char_traits;
template<> struct char_traits<char> {};

template<class _Ty> class allocator;
template<> class allocator<char> {};

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef unsigned int size_type;
};

template<class _Val_types> class _String_val {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;

    union _Bxty {                  // +0x00, 0x10 bytes
        value_type _Buf[16 / sizeof(value_type)];
        value_type *_Ptr;
    } _Bx;
    size_type _Mysize;             // +0x10
    size_type _Myres;              // +0x14
};

template<class _Base> class _String_iterator {
public:
    _String_iterator(char *_Ptr) : _Ptr(_Ptr) {}
    char *_Ptr;
};

template<class _Elem> struct _Buf {
    unsigned int _Sz;
    unsigned int _Nchrs;
    _Elem *_Chrs;

    int _Size() const { return _Nchrs; }
    const _Elem *_Str() const { return _Chrs; }
};

template<class _Elem> struct _Sequence {
    unsigned int _Sz;
    _Buf<_Elem> _Data;
    _Sequence *_Next;
};

template<class _Elem, class _Traits, class _Alloc>
class basic_string : public _String_val<_Simple_types<_Elem> > {
public:
    typedef _String_val<_Simple_types<_Elem> > _Mybase;
    typedef typename _Mybase::size_type size_type;
    typedef _String_iterator<_Mybase> iterator;

    __declspec(noinline) basic_string();
    __declspec(noinline) basic_string(size_type _Count, _Elem _Ch);
    ~basic_string() { _Tidy(true); }

    __declspec(noinline) basic_string &operator=(const basic_string &_Right);
    __declspec(noinline) basic_string &assign(const _Elem *_Ptr, size_type _Count);
    __declspec(noinline) iterator end();
    __declspec(noinline) void _Tidy(bool _Built = false, size_type _Newsize = 0);

    iterator begin() { return iterator(_Myptr()); }
    _Elem *_Myptr() { return this->_Myres < 16 ? this->_Bx._Buf : this->_Bx._Ptr; }
};

template<class _Elem>
class regex_traits {
public:
    typedef basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> > string_type;

    template<class _Iter>
    __declspec(noinline) string_type transform_primary(_Iter _First, _Iter _Last) const;
};

template<class _Elem, class _Traits, class _Alloc>
__declspec(noinline) bool operator==(const basic_string<_Elem, _Traits, _Alloc> &_Left,
    const basic_string<_Elem, _Traits, _Alloc> &_Right);

// Out-of-line bodies: only the call shapes matter for the function under test.
template<class _Elem, class _Traits, class _Alloc>
basic_string<_Elem, _Traits, _Alloc>::basic_string()
{
    _Tidy();
}

template<class _Elem, class _Traits, class _Alloc>
basic_string<_Elem, _Traits, _Alloc>::basic_string(size_type _Count, _Elem _Ch)
{
    _Tidy();
    this->_Mysize = _Count;
}

template<class _Elem, class _Traits, class _Alloc>
basic_string<_Elem, _Traits, _Alloc> &basic_string<_Elem, _Traits, _Alloc>::operator=(
    const basic_string &_Right)
{
    return assign(_Right._Mysize < 16 ? _Right._Bx._Buf : _Right._Bx._Ptr,
        _Right._Mysize);
}

template<class _Elem, class _Traits, class _Alloc>
basic_string<_Elem, _Traits, _Alloc> &basic_string<_Elem, _Traits, _Alloc>::assign(
    const _Elem *_Ptr, size_type _Count)
{
    _Tidy();
    for (size_type _Ix = 0; _Ix < _Count; ++_Ix)
        _Myptr()[_Ix] = _Ptr[_Ix];
    this->_Mysize = _Count;
    return *this;
}

template<class _Elem, class _Traits, class _Alloc>
typename basic_string<_Elem, _Traits, _Alloc>::iterator
basic_string<_Elem, _Traits, _Alloc>::end()
{
    return iterator(_Myptr() + this->_Mysize);
}

template<class _Elem, class _Traits, class _Alloc>
void basic_string<_Elem, _Traits, _Alloc>::_Tidy(bool _Built, size_type _Newsize)
{
    if (_Built && 16 <= this->_Myres)
        this->_Bx._Ptr = 0;
    this->_Myres = 15;
    this->_Mysize = _Newsize;
    _Myptr()[_Newsize] = 0;
}

template<class _Elem>
template<class _Iter>
__declspec(noinline) typename regex_traits<_Elem>::string_type
regex_traits<_Elem>::transform_primary(_Iter _First, _Iter _Last) const
{
    string_type _Result;
    _Result.assign(_First._Ptr, _Last._Ptr - _First._Ptr);
    return _Result;
}

template<class _Elem, class _Traits, class _Alloc>
__declspec(noinline) bool operator==(const basic_string<_Elem, _Traits, _Alloc> &_Left,
    const basic_string<_Elem, _Traits, _Alloc> &_Right)
{
    basic_string<_Elem, _Traits, _Alloc> _Temp;
    _Temp.assign(_Left._Mysize < 16 ? _Left._Bx._Buf : _Left._Bx._Ptr,
        _Left._Mysize);
    return _Temp._Mysize == _Right._Mysize;
}

template<class _Elem, class _RxTraits>
bool _Lookup_equiv(_Elem _Ch, const _Sequence<_Elem> *_Eq,
    const _RxTraits& _Traits)
{   // check whether _Ch is in _Eq
    typename _RxTraits::string_type _Str0;
    typename _RxTraits::string_type _Str1(1, _Ch);
    _Str1 = _Traits.transform_primary(_Str1.begin(), _Str1.end());
    while (_Eq)
    {   // look for sequence of elements that are the right size
        for (int _Ix = 0; _Ix < _Eq->_Data._Size(); _Ix += _Eq->_Sz)
        {   // look for _Ch
            _Str0.assign(_Eq->_Data._Str() + _Ix, _Eq->_Sz);
            _Str0 = _Traits.transform_primary(_Str0.begin(), _Str0.end());
            if (_Str0 == _Str1)
                return (true);
        }
        _Eq = _Eq->_Next;
    }
    return (false);
}

} // namespace std

template bool std::_Lookup_equiv<char, std::regex_traits<char> >(
    char, const std::_Sequence<char> *, const std::regex_traits<char> &);
