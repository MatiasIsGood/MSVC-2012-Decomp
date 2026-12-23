// @ 0x10101930 forced 0,5,6,8,9,11,12,13,14,7,10/1,2,3,4; frame align pad; shrinkwrap off
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::assign(
//     const char *, unsigned int) from misc.obj.
// build: ltcg
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > MiscString;

// The original is a whole-program clone: the _Trim branch is folded away (it still pops
// both args), so the assign call passes a dead register instead of a constant.
namespace std {
template <>
__declspec(noinline) bool MiscString::_Grow(MiscString::size_type _Newsize, bool)
{
    if (max_size() < _Newsize)
        reinterpret_cast<std::string &>(*this)._Xlen();
    if (this->_Myres < _Newsize)
        _Copy(_Newsize, this->_Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}
} // namespace std

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
