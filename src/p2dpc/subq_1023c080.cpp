// build: ltcg
// @ 0x1023c080 exact
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::seekpos
// The streambuf members and _BADOFF come from msvcp110.dll; the original calls them
// through their import slots, so they are declared here as dllimport.

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class T> struct char_traits;

struct ios_base {
    enum seekdir { beg, cur, end };
    enum openmode { in = 0x01, out = 0x02 };
};

template<class _Statetype>
class fpos {
public:
    fpos(long long _Off = 0) : _Myoff(_Off), _Fpos(0), _Mystate() {}
    operator long long() const { return _Myoff + _Fpos; }
private:
    long long _Myoff;
    long long _Fpos;
    _Statetype _Mystate;
};

extern __declspec(dllimport) const long long _BADOFF;

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    virtual ~basic_streambuf();
protected:
    E *eback() const;
    E *gptr() const;
    E *pbase() const;
    E *pptr() const;
    E *epptr() const;
    void gbump(int _Off);
    void pbump(int _Off);
    void setp(E *_First, E *_Next, E *_Last);
private:
    E *_Gfirst;
    E *_Pfirst;
    E **_IGfirst;
    E **_IPfirst;
    E *_Gnext;
    E *_Pnext;
    E **_IGnext;
    E **_IPnext;
    int _Gcount;
    int _Pcount;
    int *_IGcount;
    int *_IPcount;
protected:
    void *_Plocale;
};

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    typedef basic_streambuf<E, Tr> _Mysb;
    typedef fpos<int> pos_type;
    typedef int _Strstate;
protected:
    virtual pos_type seekpos(pos_type _Ptr, int _Mode);
private:
    E *_Seekhigh;
    _Strstate _Mystate;
    Alloc _Al;
};

} // namespace std

std::fpos<int> std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::seekpos(
    std::fpos<int> _Ptr, int _Mode)
{
    long long _Off = (long long)_Ptr;
    if (_Mysb::pptr() != 0 && _Seekhigh < _Mysb::pptr())
        _Seekhigh = _Mysb::pptr();	// update high-water pointer

    if (_Off == _BADOFF)
        ;
    else if (_Mode & ios_base::in && _Mysb::gptr() != 0)
    {	// position within read buffer
        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
        {	// change read position
            _Mysb::gbump((int)(_Mysb::eback() - _Mysb::gptr() + _Off));
            if (_Mode & ios_base::out && _Mysb::pptr() != 0)
                _Mysb::setp(_Mysb::pbase(), _Mysb::gptr(), _Mysb::epptr());
        }
        else
            _Off = _BADOFF;
    }
    else if (_Mode & ios_base::out && _Mysb::pptr() != 0)
    {	// position within write buffer
        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
            _Mysb::pbump((int)(_Mysb::eback() - _Mysb::pptr() + _Off));
        else
            _Off = _BADOFF;
    }
    else
        _Off = _BADOFF;	// neither read nor write buffer selected, fail

    return pos_type(_Off);
}
