// build: ltcg
// Library basic_string member from list.obj: append(unsigned int, char).
// The original link (LTCG) kept _Xlen out of line and did not read the fill
// character at the _Chassign call; the explicit specializations below keep
// the same call shape.
#include "pool.h"
#include <string>

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;

namespace std {
template<> __declspec(noinline) void ListerString::_Xlen() const
{
    _Xlength_error("string too long");
}

template<> __declspec(noinline) void ListerString::_Chassign(
    size_type _Off, size_type _Count, char)
{
    std::char_traits<char>::assign(_Myptr() + _Off, _Count, ' ');
}
}

// @ 0x101d0fb0 open 97% layout: _Xlen call block sunk to the end, the original keeps it inline
template ListerString &ListerString::append(unsigned int, char);
