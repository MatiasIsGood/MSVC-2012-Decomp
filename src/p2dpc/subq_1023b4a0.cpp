// build: ltcg /Ob0
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char>>
// member from p2dpc.obj.
//
// Hand-declared because the original's basic_stringbuf comes from an older
// STL revision: the state bits differ (allocated 1, constant 2, noread 4,
// append 8) and _Seekhigh/_Mystate sit at 0x38/0x3c, right after the
// basic_streambuf base. The body is the shipped <sstream> overflow logic.
#include <streambuf>
#include "pool.h"
#include "tuple.h"

bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

namespace std {
template<class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
protected:
    virtual int overflow(int _Meta);
    _Elem *_Seekhigh;
    int _Mystate;
};
} // namespace std

// @ 0x1023b4a0 exact
int std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::overflow(int _Meta)
{
    if (_Mystate & 2) // _Constant
        return -1;
    int _Eof = -1;
    // _Traits::eq_int_type(_Traits::eof(), _Meta): the original's eq_int_type
    // COMDAT was folded into TupleType::EquivType (identical code).
    if (TupleType::EquivType(*(const TupleType *)&_Eof, *(const TupleType *)&_Meta))
        return _Meta == -1 ? 0 : _Meta; // _Traits::not_eof(_Meta)

    if (_Mystate & 8 // _Append
        && pptr() != 0 && pptr() < _Seekhigh)
        setp(pbase(), _Seekhigh, epptr());

    if (pptr() != 0 && pptr() < epptr()) {
        *_Pninc() = (char)_Meta;
        return _Meta;
    }

    size_t _Oldsize = pptr() == 0 ? 0 : epptr() - eback();
    size_t _Newsize = _Oldsize;
    size_t _Inc = _Newsize / 2 < 0x20 ? 0x20 : _Newsize / 2;

    while (0 < _Inc && 0x7fffffff - _Inc < _Newsize)
        _Inc /= 2;
    if (_Inc == 0)
        return -1;

    _Newsize += _Inc;
    char *_Newptr = getmem(8, (unsigned)_Newsize); // _Al.allocate(_Newsize)
    char *_Oldptr = eback();

    if (0 < _Oldsize)
        char_traits<char>::copy(_Newptr, _Oldptr, _Oldsize);

    if (_Oldsize == 0) {
        _Seekhigh = _Newptr;
        setp(_Newptr, _Newptr + _Newsize);
        if (_Mystate & 4) // _Noread
            setg(_Newptr, 0, _Newptr);
        else
            setg(_Newptr, _Newptr, _Newptr + 1);
    } else {
        _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
        setp(_Newptr + (pbase() - _Oldptr), _Newptr + (pptr() - _Oldptr),
             _Newptr + _Newsize);
        if (_Mystate & 4) // _Noread
            setg(_Newptr, 0, _Newptr);
        else
            setg(_Newptr, _Newptr + (gptr() - _Oldptr), pptr() + 1);
    }
    _Mystate |= 1; // _Allocated
    *_Pninc() = (char)_Meta;
    return _Meta;
}
