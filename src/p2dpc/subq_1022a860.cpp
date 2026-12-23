// @ 0x1022a860 exact
#include <vector>

// The original inlines _Vb_iterator::operator+ (and its operator+=) but keeps
// _Vb_const_iterator::operator+= as a call, so spell the body out.
template<>
std::_Vb_reference<std::_Wrap_alloc<std::allocator<unsigned int> > >
std::vector<bool, std::allocator<bool> >::operator[](size_type _Off)
{
    std::_Vb_const_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > >
        _Tmp(this->_Myvec._Myfirst, this);
    _Tmp += _Off;
    return std::_Vb_reference<std::_Wrap_alloc<std::allocator<unsigned int> > >(_Tmp);
}

template class std::vector<bool, std::allocator<bool> >;
