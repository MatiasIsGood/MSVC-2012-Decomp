// build: ltcg /Zc:wchar_t-
// Library string member from debug.obj.
#include "pool.h"
#define private public
#include <string>
#undef private

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > String;

// All _Xran instantiations are identical and folded by ICF, so the original's
// erase calls the basic_string<char> copy. The original build did not treat it
// as noreturn (the code after the call is laid out as reachable).
namespace std {
template <>
__declspec(noinline) void basic_string<char, char_traits<char>, allocator<char> >::_Xran() const
{
    _Xout_of_range("invalid string position");
}
} // namespace std

// @ 0x101c0870 forced 0,1,2,3,4,5
template <>
String &String::erase(String::size_type _Off)
{
    if (this->_Mysize < _Off)
        reinterpret_cast<std::string &>(*this)._Xran();
    _Eos(_Off);
    return (*this);
}

// Keep the specialized erase emitted even though nothing calls it.
String &(String::*g_erase_101c0870)(String::size_type) = &String::erase;
