// @ 0x101d0b90 exact
// std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
//     UTCPoolAllocator<8, LISTER_BUFFER *>, false> >::_Assign_rv
// Hand-declared STL pieces: _Container_base0::_Swap_all is the imported call in
// the original (not the header's empty inline).
#include "pool.h"

class LISTER_BUFFER {
public:
    struct ListBufferSorter;
};

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Swap_all(_Container_base0 &);
};

template<class _Kty, class _Pr, class _Alloc, bool _Mfl>
class _Tset_traits { };

template<class _Traits>
class _Tree : public _Container_base0 {
public:
    typedef _Tree<_Traits> _Myt;

    void _Assign_rv(_Myt &&_Right)
    {   // assign by moving _Right
        this->_Swap_all(_Right);
        _STD swap(this->_Myhead, _Right._Myhead);
        _STD swap(this->_Mysize, _Right._Mysize);
    }

    void *_Myhead;                             // +0
    unsigned _Mysize;                          // +4
};

} // namespace std

template class std::_Tree<std::_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
    UTCPoolAllocator<8, LISTER_BUFFER *>, false> >;
