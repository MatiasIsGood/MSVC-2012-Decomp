// build: /D_HAS_EXCEPTIONS=0 ltcg
// @ 0x101ac2a0 forced 0,2,6,7,9,10,11,12,13,14,15,8,1/3,4,5; frame align pad
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::_Copy
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > MiscString;

// Keep _Tidy out of line, as it is in the original (its body is not compared here).
template <> __declspec(noinline) void MiscString::_Tidy(bool _Built, unsigned int _Newsize)
{
    if (_Built && this->_BUF_SIZE <= this->_Myres) {
        pointer _Ptr = this->_Bx._Ptr;
        this->_Getal().destroy(&this->_Bx._Ptr);
        if (0 < _Newsize)
            std::char_traits<char>::copy(this->_Bx._Buf, _Ptr, _Newsize);
        this->_Getal().deallocate(_Ptr, this->_Myres + 1);
    }
    this->_Myres = this->_BUF_SIZE - 1;
    _Eos(_Newsize);
}

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
