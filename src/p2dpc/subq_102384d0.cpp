// @ 0x102384d0 forced shrinkwrap off
// std::_Parser<const char *, char, std::regex_traits<char> >::_AtomEscape from p2dpc.obj.
//
// The original was built with STL headers that keep _Vb_reference::operator bool
// out of line; these headers define it inline, so the class is specialized here.
#include <regex>

namespace std {

template <>
class _Vb_reference<_Wrap_alloc<allocator<unsigned int> > >
    : public _Vb_iter_base<_Wrap_alloc<allocator<unsigned int> > >
{
    typedef _Vb_iter_base<_Wrap_alloc<allocator<unsigned int> > > _Mybase;
public:
    _Vb_reference(const _Mybase& _Right)
        : _Mybase(_Right)
    {
    }

    __declspec(noinline) operator bool() const;
};

__declspec(noinline)
_Vb_reference<_Wrap_alloc<allocator<unsigned int> > >::operator bool() const
{
    return ((*_Myptr & (1 << _Myoff)) != 0);
}

}

template void std::_Parser<const char *, char, std::regex_traits<char> >::_AtomEscape();
