// build: ltcg
// @ 0x10101ac0 forced 0,2,4,8,3,1/5,6,7; frame align pad
// Library string member from misc.obj: basic_string<char, char_traits<char>,
// UTCPoolAllocator<8, char> >::_Grow. The original is a whole-program clone: the _Trim
// branch is folded away (it still pops both args).
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > MiscString;

// _Xlen is identical in every string instantiation; the original's call was
// ICF-folded to the basic_string<char> copy and stays out of line there.
namespace std {
template <>
__declspec(noinline) void basic_string<char, char_traits<char>, allocator<char> >::_Xlen() const
{
    _Xlength_error("string too long");
}
} // namespace std

template <>
bool MiscString::_Grow(MiscString::size_type _Newsize, bool)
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
bool (MiscString::*g_grow_10101ac0)(MiscString::size_type, bool) = &MiscString::_Grow;
