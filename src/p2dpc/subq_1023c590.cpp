// build: ltcg
// @ 0x1023c590 forced recalc * on
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
//     UTCPoolAllocator<8, unsigned short> >::underflow
// The streambuf members come from msvcp110.dll; the original calls them
// through their import slots, so they are declared here as dllimport.

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class T> struct char_traits;

template<> struct char_traits<unsigned short> {
    typedef unsigned short int_type;
    static int_type eof() { return 0xffff; }
    static int_type to_int_type(unsigned short _C) { return _C; }
};

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    virtual ~basic_streambuf();
protected:
    E *eback() const;
    E *gptr() const;
    E *egptr() const;
    E *pptr() const;
    void setg(E *_First, E *_Next, E *_Last);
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
    typedef Tr _Traits;
    typedef typename Tr::int_type int_type;
    enum { _Noread = 4 };	// character array cannot be read
protected:
    virtual int_type underflow();
private:
    E *_Seekhigh;
    int _Mystate;
    Alloc _Al;
};

} // namespace std

std::char_traits<unsigned short>::int_type
std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >::underflow()
{
    if (_Mysb::gptr() == 0)
        return _Traits::eof();	// no character buffer, fail
    else if (_Mysb::gptr() < _Mysb::egptr())
        return _Traits::to_int_type(*_Mysb::gptr());	// return buffered
    else if (_Mystate & _Noread || _Mysb::pptr() == 0
        || _Mysb::pptr() <= _Mysb::gptr() && _Seekhigh <= _Mysb::gptr())
        return _Traits::eof();	// can't read, fail
    else
    {	// extend read buffer into written area, then return buffered
        if (_Seekhigh < _Mysb::pptr())
            _Seekhigh = _Mysb::pptr();
        _Mysb::setg(_Mysb::eback(), _Mysb::gptr(), _Seekhigh);
        return _Traits::to_int_type(*_Mysb::gptr());
    }
}
