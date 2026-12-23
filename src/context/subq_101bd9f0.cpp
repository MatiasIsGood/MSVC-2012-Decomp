// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
// UTCPoolAllocator<8, unsigned short>>::seekpos, a member from context.obj.
//
// Hand-declared like src/p2dpc/subq_1023b4a0.cpp: the original's basic_stringbuf
// comes from an older STL revision whose basic_streambuf members lived in the
// DLL (dllimport calls) and whose _Seekhigh/_Mystate sit at 0x38/0x3c right
// after the 0x38-byte base.
#include <iosfwd>
#include "pool.h"

namespace std {
template<class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual ~basic_streambuf() {}
protected:
    __declspec(dllimport) _Elem *eback() const;
    __declspec(dllimport) _Elem *gptr() const;
    __declspec(dllimport) _Elem *pbase() const;
    __declspec(dllimport) _Elem *pptr() const;
    __declspec(dllimport) _Elem *epptr() const;
    __declspec(dllimport) void gbump(int);
    __declspec(dllimport) void setp(_Elem *, _Elem *, _Elem *);
    __declspec(dllimport) void pbump(int);
    char _pad[0x34];
};

template<class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
protected:
    virtual fpos<int> seekpos(fpos<int>, int);
    _Elem *_Seekhigh;                              // 0x38
    int _Mystate;                                  // 0x3c
};
} // namespace std

// @ 0x101bd9f0 exact
std::fpos<int> std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >::seekpos(std::fpos<int> _Ptr, int _Mode)
{
    streamoff _Off = (streamoff)_Ptr;
    if (pptr() != 0 && _Seekhigh < pptr())
        _Seekhigh = pptr(); // update high-water pointer

    if (_Off == _BADOFF)
        ;
    else if (_Mode & 1 && gptr() != 0) {
        // position within read buffer
        if (0 <= _Off && _Off <= _Seekhigh - eback()) {
            // change read position
            gbump((int)(eback() - gptr() + _Off));
            if (_Mode & 2 && pptr() != 0)
                setp(pbase(), gptr(), epptr()); // change write position to match
        } else
            _Off = _BADOFF;
    } else if (_Mode & 2 && pptr() != 0) {
        // position within write buffer
        if (0 <= _Off && _Off <= _Seekhigh - eback())
            pbump((int)(eback() - pptr() + _Off)); // change write position
        else
            _Off = _BADOFF;
    } else
        _Off = _BADOFF; // neither read nor write buffer selected, fail
    return (fpos<int>(_Off));
}
