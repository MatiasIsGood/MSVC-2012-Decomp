// build: ltcg
// Library string members from list.obj.
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> > ListerString;

// _Xlen is identical in every string instantiation; the original's call was
// ICF-folded to the basic_string<char> copy and stays out of line there.
namespace std {
template <>
__declspec(noinline) void basic_string<char, char_traits<char>, allocator<char> >::_Xlen() const
{
    _Xlength_error("string too long");
}
} // namespace std

// @ 0x101d0da0 forced 0,1,2,3,4,5,6,7,8
// _Grow with _Trim folded to false (every caller passes the default).
template <>
bool ListerString::_Grow(ListerString::size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        reinterpret_cast<std::string &>(*this)._Xlen();
    if (this->_Myres < _Newsize)
        _Copy(_Newsize, this->_Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}

// Keep the specialized _Grow emitted even though nothing calls it.
bool (ListerString::*g_grow_101d0da0)(ListerString::size_type, bool) = &ListerString::_Grow;
