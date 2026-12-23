// build: ltcg /Ob1 /EHs-c- /GS
// @ 0x1023c300 open 83% regalloc: this/result swapped to ebx/esi and return pointer spilled; streambuf IAT loads CSE'd into esi
// basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
// UTCPoolAllocator<8, unsigned short> >::str() const from p2dpc.obj.
// Hand-declared: the original's STL is older than the VC11 headers, so the
// streambuf accessors are import-table calls and the pool string members are
// out-of-line calls.
template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class T> struct char_traits;

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
protected:
    E *pptr() const;
    E *pbase() const;
    E *gptr() const;
    E *eback() const;
    E *egptr() const;
    char _Base[0x38];
};

template<class E, class Tr, class Alloc>
class basic_string {
public:
    basic_string();
    basic_string(const E *, unsigned int);
    basic_string(const basic_string &);
    ~basic_string() { _Tidy(true, 0); }
    void _Tidy(bool, unsigned int);
private:
    E _Buf[16 / sizeof(E)];
    unsigned int _Mysize;
    unsigned int _Myres;
};

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    enum { _Constant = 2, _Noread = 4 };
    typedef basic_string<E, Tr, Alloc> _Mystr;
    typedef basic_streambuf<E, Tr> _Mysb;

    _Mystr str() const;

protected:
    E *_Seekhigh;   // 0x38
    int _Mystate;   // 0x3c
};

template<class E, class Tr, class Alloc>
basic_string<E, Tr, Alloc> basic_stringbuf<E, Tr, Alloc>::str() const
{
    if (!(_Mystate & _Constant) && _Mysb::pptr() != 0)
    {   // writable, make string from write buffer
        _Mystr _Str(_Mysb::pbase(), (_Seekhigh < _Mysb::pptr()
            ? _Mysb::pptr() : _Seekhigh) - _Mysb::pbase());
        return (_Str);
    }
    else if (!(_Mystate & _Noread) && _Mysb::gptr() != 0)
    {   // readable, make string from read buffer
        _Mystr _Str(_Mysb::eback(), _Mysb::egptr() - _Mysb::eback());
        return (_Str);
    }
    else
    {   // inaccessible, return empty string
        _Mystr _Nul;
        return (_Nul);
    }
}

} // namespace std

template std::basic_string<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >
std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >::str() const;
