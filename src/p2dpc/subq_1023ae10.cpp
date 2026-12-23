// build: ltcg
// @ 0x1023ae10 forced frame align pad
// std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::assign(const _Elem *, size_type)
#include "pool.h"
#include <string>

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > UString;

template <>
UString& UString::assign(const unsigned short *_Ptr, UString::size_type _Count)
{   // assign [_Ptr, _Ptr + _Count)
    if (_Inside(_Ptr))
        return (assign(*this, _Ptr - this->_Myptr(), _Count));    // substring

    if (_Grow(_Count))
        {   // make room and assign new stuff
        std::char_traits<unsigned short>::copy(this->_Myptr(), _Ptr, _Count);
        _Eos(_Count);
        }
    return (*this);
}

// the address of the specialization keeps it in the object
UString& (UString::*subq_1023ae10_assign_fn)(const unsigned short *, UString::size_type) = &UString::assign;
