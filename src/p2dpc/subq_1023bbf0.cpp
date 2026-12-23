// @ 0x1023bbf0 open 85% other: original calls basic_streambuf<char> members through the IAT; dllimport form lets c2 cache __imp_?pptr in edi (5 sites), a named IAT-slot pointer changes register allocation instead
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::seekoff
// The streambuf members are msvcp110 imports; the original calls them through their IAT slots.
template<int _Pool, class _Ty> class UTCPoolAllocator {};

namespace std {

template<class _Elem> struct char_traits;

struct ios_base {
    enum seekdir { beg, cur, end };
    enum openmode { in = 0x01, out = 0x02 };
};

template<class _Statetype>
class fpos {
public:
    fpos(long long _Off = 0) : _Myoff(_Off), _Fpos(0), _Mystate() {}
private:
    long long _Myoff;
    long long _Fpos;
    _Statetype _Mystate;
};

extern __declspec(dllimport) const long long _BADOFF;

template<class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual ~basic_streambuf() {}
protected:
    __declspec(dllimport) _Elem *eback() const;
    __declspec(dllimport) _Elem *gptr() const;
    __declspec(dllimport) _Elem *pptr() const;
    __declspec(dllimport) _Elem *pbase() const;
    __declspec(dllimport) _Elem *epptr() const;
    __declspec(dllimport) void gbump(int _Off);
    __declspec(dllimport) void pbump(int _Off);
    __declspec(dllimport) void setp(_Elem *_First, _Elem *_Next, _Elem *_Last);
    _Elem *_Gfirst, *_Glast, *_Gnext;
    _Elem *_Pfirst, *_Plast, *_Pnext;
    void *_Loc;
    int _Nback;
    _Elem *_Back;
    int _Reserved[4];	// the original's basic_streambuf is 0x38 bytes
};

template<class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
public:
    typedef basic_streambuf<_Elem, _Traits> _Mysb;
    typedef int _Strstate;
protected:
    virtual fpos<int> seekoff(long long _Off, int _Way, int _Which);
private:
    _Elem *_Seekhigh;
    _Strstate _Mystate;
    _Alloc _Al;
};

} // namespace std

std::fpos<int> std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::seekoff(
    long long _Off, int _Way, int _Which)
{
    if (_Mysb::pptr() != 0 && _Seekhigh < _Mysb::pptr())
        _Seekhigh = _Mysb::pptr();	// update high-water pointer

    if (_Which & ios_base::in && _Mysb::gptr() != 0)
    {	// position within read buffer
        if (_Way == ios_base::end)
            _Off += (long long)(_Seekhigh - _Mysb::eback());
        else if (_Way == ios_base::cur && (_Which & ios_base::out) == 0)
            _Off += (long long)(_Mysb::gptr() - _Mysb::eback());
        else if (_Way != ios_base::beg)
            _Off = _BADOFF;

        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
        {	// change read position
            _Mysb::gbump((int)(_Mysb::eback() - _Mysb::gptr() + _Off));
            if (_Which & ios_base::out && _Mysb::pptr() != 0)
                _Mysb::setp(_Mysb::pbase(), _Mysb::gptr(), _Mysb::epptr());
        }
        else
            _Off = _BADOFF;
    }
    else if (_Which & ios_base::out && _Mysb::pptr() != 0)
    {	// position within write buffer
        if (_Way == ios_base::end)
            _Off += (long long)(_Seekhigh - _Mysb::eback());
        else if (_Way == ios_base::cur)
            _Off += (long long)(_Mysb::pptr() - _Mysb::eback());
        else if (_Way != ios_base::beg)
            _Off = _BADOFF;

        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
            _Mysb::pbump((int)(_Mysb::eback() - _Mysb::pptr() + _Off));
        else
            _Off = _BADOFF;
    }
    else if (_Off != 0)
        _Off = _BADOFF;

    return fpos<int>(_Off);
}
