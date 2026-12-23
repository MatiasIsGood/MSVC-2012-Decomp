// @ 0x101d1600 exact
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::swap
// Hand-declared STL pieces: _Container_base0::_Swap_all is the imported call in
// the original (the header's empty inline is not what the original was built
// from), and _Swap_bx stays out of line.
#include "pool.h"

namespace std {

template<class _Elem> struct char_traits;

struct _Container_base0 {
    __declspec(dllimport) void _Swap_all(_Container_base0 &);
};

template<class _Elem, class _Traits, class _Alloc>
class basic_string : public _Container_base0 {
public:
    typedef basic_string<_Elem, _Traits, _Alloc> _Myt;

    void _Swap_bx(_Myt &);

    void swap(_Myt &_Right)
    {   // exchange contents with _Right
        if (this != &_Right)
            {   // different, worth swapping
            this->_Swap_all(_Right);
            _Swap_bx(_Right);
            _STD swap(this->_Mysize, _Right._Mysize);
            _STD swap(this->_Myres, _Right._Myres);
            }
    }

    union _Bxty {                              // +0x00, 0x10 bytes
        _Elem *_Ptr;
        _Elem _Buf[16 / sizeof(_Elem)];
    } _Bx;
    unsigned _Mysize;                          // +0x10
    unsigned _Myres;                           // +0x14
};

} // namespace std

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
