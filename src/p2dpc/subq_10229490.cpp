// build: ltcg /GS /EHs-c-
// @ 0x10229490 open 78% regalloc: this kept in ebx and _Last reloaded from the stack; the original spills this to [ebp-0x30], keeps _Last in ebx and has a 4-byte frame pad (forceable) plus a push ecx/pop ecx artifact around the _Getcoll call
// std::_Regex_traits<char>::transform_primary<char *> and <const char *> from
// p2dpc.obj (ICF-merged in the original).  The body is the plain STL header
// one: every library call stays out of line, only the vector accessors fold.
namespace std {

template<class _Elem> struct char_traits;
template<class _Ty> class allocator;

template<class _Elem, class _Traits, class _Ax> class basic_string {
public:
    basic_string();
    basic_string& operator=(const basic_string&);
    void _Tidy(bool _Built, unsigned int _Newsize);

private:
    union {
        char _Buf[16];
        _Elem *_Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};

template<class _Elem, class _Ax> class vector {
public:
    template<class _Iter>
    vector(_Iter _First, _Iter _Last, void **_P = 0);

    void _Tidy();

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

template<class _Elem, class _Ax>
template<class _Iter>
vector<_Elem, _Ax>::vector(_Iter _First, _Iter _Last, void **)
{
    _Elem *_P = new _Elem[64];
    _Myfirst = _P;
    for (; _First != _Last; ++_First)
        *_P++ = *_First;
    _Mylast = _Myend = _P;
}

}

#pragma inline_depth(0)
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::_Regex_traits<char>::transform_primary<char *>(char *, char *) const;
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::_Regex_traits<char>::transform_primary<const char *>(const char *,
    const char *) const;
