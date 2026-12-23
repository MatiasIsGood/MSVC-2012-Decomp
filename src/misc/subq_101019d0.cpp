// @ 0x101019d0 forced 0,5,7,8,9,11,12,14,15,16,17,10,13,6/1,2,3,4; frame align pad; shrinkwrap off
// std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::append(
//     const char *, unsigned int) from misc.obj. Same class as the matched 0x10101930.
// build: ltcg
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > MiscString;

// The original is a whole-program clone: the _Trim branch is folded away (the bool is never
// read), so the append call passes a dead register instead of a constant.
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

// _Xlen stays out of line; the original link kept the std::string body's name for it.
template <>
__declspec(noinline) __declspec(noreturn) void MiscString::_Xlen() const
{
    _Xlength_error("string too long");
}
} // namespace std

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
