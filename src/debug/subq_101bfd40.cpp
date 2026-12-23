// build: ltcg
// std::basic_string<unsigned short, char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short>
// >::_Assign_rv from debug.obj: the small-buffer branch copies (_Traits::move, _Mysize + 1),
// the heap branch steals the pointer through allocator construct and tidies the source.
#include <string>
#include "pool.h"

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > UString;

namespace std {
// The original keeps the _Tidy call; a noinline specialization stops the inliner from folding it in.
template<> __declspec(noinline) void UString::_Tidy(bool _Built, size_type _Newsize)
{   // initialize buffer, deallocating any storage
    if (!_Built)
        ;
    else if (this->_BUF_SIZE <= this->_Myres)
        {   // copy any leftovers to small buffer and deallocate
        pointer _Ptr = this->_Bx._Ptr;
        this->_Getal().destroy(&this->_Bx._Ptr);
        if (0 < _Newsize)
            traits_type::copy(this->_Bx._Buf, _Ptr, _Newsize);
        this->_Getal().deallocate(_Ptr, this->_Myres + 1);
        }
    this->_Myres = this->_BUF_SIZE - 1;
    _Eos(_Newsize);
}
}

// @ 0x101bfd40 exact
template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
