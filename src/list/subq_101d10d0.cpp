// build: ltcg
// @ 0x101d10d0 exact
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::assign(const _Myt&, size_type, size_type)
// The original is the whole-program-link specialization: every caller passed _Roff == 0 and
// _Count == npos, so neither argument is read.
#include "fleet/list_s050.h"
#include <string>

template <>
ListerString& ListerString::assign(const ListerString& _Right, size_type, size_type)
{
    size_type _Num = _Right.size();
    if (_Num > npos)
        _Num = npos;    // kept: c2 does not prove a size_type <= npos
    if (this == &_Right)
        erase(_Num), erase(size_type(0), size_type(0));
    else if (_Grow(_Num))
        {   // make room and assign new stuff
        std::char_traits<char>::copy(_Myptr(), _Right._Myptr(), _Num);
        _Eos(_Num);
        }
    return (*this);
}

// the address of the specialization keeps it in the object
ListerString& (ListerString::*subq_101d10d0_assign_fn)(const ListerString&,
    ListerString::size_type, ListerString::size_type) = &ListerString::assign;
