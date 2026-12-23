// build: ltcg /GS /EHs-c-
// @ 0x10229540 open 89% frame: the 4-byte pad is proven with prove_layout --force frame:align=pad (everything but the next item then matches); the original's extra push ecx/pop ecx around the _Getcoll call is not reproduced by any source shape tried
// std::_Regex_traits<char>::transform_primary<_String_iterator<...> > from
// p2dpc.obj.  The body is the plain STL header one: every library call stays
// out of line, only the vector accessors fold.
namespace std {

template<class _Elem> struct char_traits;
template<class _Ty> class allocator;
template<class _Elem> class _Regex_traits;

template<class _Elem, class _Traits, class _Ax> class basic_string {
public:
    basic_string();
    basic_string& operator=(const basic_string&);

protected:
    void _Tidy(bool _Built, unsigned int _Newsize);
    template<class> friend class _Regex_traits;

private:
    union {
        char _Buf[16];
        _Elem *_Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};

template<class _Ty> struct _Simple_types;

template<class _Val> class _String_val;

template<class _Val> class _String_const_iterator {
public:
    bool operator!=(const _String_const_iterator&) const;
    _Val *_Ptr;
};

template<class _Val> class _String_iterator : public _String_const_iterator<_Val> {
};

template<class _Elem, class _Ax> class vector {
public:
    template<class _Iter>
    vector(_Iter _First, _Iter _Last, void **_P = 0);

protected:
    void _Tidy();
    template<class> friend class _Regex_traits;

public:
    __forceinline _Elem *begin() { return _Myfirst; }
    __forceinline unsigned int size() const
    {
        return (unsigned int)(_Mylast - _Myfirst);
    }

    _Elem *_Myfirst;
    _Elem *_Mylast;
    _Elem *_Myend;
};

template<class _Elem> class ctype {
public:
    __declspec(dllimport) const _Elem *tolower(_Elem *, const _Elem *) const;
};

template<class _Elem> class collate {
public:
    basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> >
        transform(const _Elem *, const _Elem *) const;
};

template<class _Elem> class _Regex_traits {
public:
    template<class _FwdIt>
    basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> >
        transform_primary(_FwdIt _First, _FwdIt _Last) const
    {
        basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> > _Res;

        if (_First != _Last)
            {
            vector<_Elem, allocator<_Elem> > _Temp(_First, _Last);

            _Getctype()->tolower(&*_Temp.begin(),
                &*_Temp.begin() + _Temp.size());
            basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> > _Tmp =
                _Getcoll()->transform(&*_Temp.begin(),
                    &*_Temp.begin() + _Temp.size());
            _Res = _Tmp;
            _Tmp._Tidy(true, 0);
            _Temp._Tidy();
            }
        return (_Res);
    }

    const ctype<_Elem> *_Getctype() const;
    const collate<_Elem> *_Getcoll() const;
};

// Stand-in for the real range constructor: its body is never compared, only
// its name and the fact that the third argument is unread.
template<class _Elem, class _Ax>
template<class _Iter>
vector<_Elem, _Ax>::vector(_Iter, _Iter, void **)
{
    _Myfirst = _Mylast = _Myend = 0;
}

}

typedef std::_String_iterator<std::_String_val<std::_Simple_types<char> > >
    _StrIt;

#pragma inline_depth(0)
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::_Regex_traits<char>::transform_primary<_StrIt>(_StrIt, _StrIt) const;
